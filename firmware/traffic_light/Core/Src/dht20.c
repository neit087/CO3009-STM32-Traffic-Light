#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
// One driver tick is 100 ms; 50 ticks between measurement triggers.
#define SAMPLE_PERIOD_TICKS 50U
#define DHT_ADDR (0x38 << 1)
int temperature_c, humidity_pct, climate_valid;
static enum { CHECK, RESET_SEND, RESET_READ, RESET_WRITE, TRIGGER, READ } step;
static const uint8_t registers[] = {0x1B, 0x1C, 0x1E};
static uint8_t index_reg, reset_data[3], wait_ticks;

static int send(uint8_t *data, int size) {
    return HAL_I2C_Master_Transmit(&hi2c1, DHT_ADDR, data, size, 4) == HAL_OK;
}
static int receive(uint8_t *data, int size) {
    return HAL_I2C_Master_Receive(&hi2c1, DHT_ADDR, data, size, 4) == HAL_OK;
}
static uint8_t crc8(const uint8_t *data) {
    uint8_t crc = 0xff;
    for (int i = 0; i < 6; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++)
            crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : crc << 1;
    }
    return crc;
}

// Called every 100 ms. Conversion and register settling happen between calls.
void dht20_run(void) {
    uint8_t data[7];
    uint8_t command[] = {0xAC, 0x33, 0x00};
    if (wait_ticks) {
        wait_ticks--;
        return;
    }
    switch (step) {
    case CHECK:
        if (!receive(data, 1)) break;
        index_reg = 0;
        step = ((data[0] & 0x18) == 0x18) ? TRIGGER : RESET_SEND;
        return;
    case RESET_SEND:
        command[0] = registers[index_reg];
        command[1] = 0;
        if (!send(command, 3)) break;
        step = RESET_READ;
        return;
    case RESET_READ:
        if (!receive(reset_data, 3)) break;
        step = RESET_WRITE;
        return;
    case RESET_WRITE:
        reset_data[0] = 0xB0 | registers[index_reg];
        if (!send(reset_data, 3)) break;
        step = (++index_reg == sizeof registers) ? CHECK : RESET_SEND;
        return;
    case TRIGGER:
        if (!send(command, 3)) break;
        step = READ;
        return;
    case READ:
        if (!receive(data, 7) || (data[0] & 0x80) || crc8(data) != data[6]) break;
        uint32_t rh = ((uint32_t)data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
        uint32_t temp = ((uint32_t)(data[3] & 15) << 16) | (data[4] << 8) | data[5];
        humidity_pct = (rh * 100 + 524288) >> 20;
        temperature_c = (int)((temp * 200 + 524288) >> 20) - 50;
        climate_valid = 1;
        step = TRIGGER;
        wait_ticks = SAMPLE_PERIOD_TICKS - 2U; // READ and the next TRIGGER each take a tick.
        return;
    }
    climate_valid = 0;
    step = CHECK;
    wait_ticks = SAMPLE_PERIOD_TICKS - 1U;
}
