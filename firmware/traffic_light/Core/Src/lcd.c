#include "lcd.h"
#include "main.h"
#include "global.h"
#include "software_timer.h"
#include "dht20.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;
// HD44780 via PCF8574: P0=RS, P1=RW, P2=EN, P3=backlight.
static const uint8_t addresses[] = {0x21, 0x27, 0x3F};
static uint8_t address, init_step, retry, row;
static char previous[2][17];

static void nibble(uint8_t *out, uint8_t value, uint8_t rs) {
    out[0] = (value & 0xF0) | 8 | rs;
    out[1] = out[0] | 4;
    out[2] = out[0];
}

static void encode(uint8_t *out, uint8_t value, uint8_t rs) {
    nibble(out, value, rs);
    nibble(out + 3, value << 4, rs);
}

static int write_lcd(uint8_t *out, int size) {
    if (HAL_I2C_Master_Transmit(&hi2c1, address, out, size, 15) == HAL_OK) return 1;
    address = init_step = 0;
    retry = 50;
    memset(previous, 0, sizeof previous);
    return 0;
}

static void format_line(char line[17]) {
    static const char *const names[] = {"Red", "Green", "Yellow"};
    if (mode == TUNING) {
        if (!row) snprintf(line, 17, "SET %s %ds", names[field], draft[field]);
        else strcpy(line, invalid_time ? "Need R=G+Y" : "1:Save 2:Select");
    } else if (!row) {
        if (mode == MANUAL) snprintf(line, 17, "MAN %s 234:Next", phase_name[phase]);
        else snprintf(line, 17, "AUTO %s %ds", phase_name[phase], (timer_counter[0] + 99) / 100);
    } else if (climate_valid) {
        snprintf(line, 17, "T:%dC RH:%d%%", temperature_c, humidity_pct);
    } else {
        strcpy(line, "DHT20: --");
    }
}

// One initialisation command or changed row per task invocation.
void lcd_run(void) {
    static const uint8_t init[] = {0x30,0x30,0x30,0x20,0x28,0x0C,0x06,0x01};
    uint8_t out[6 * 17];
    if (retry) { retry--; return; }
    if (!address) {
        for (unsigned i = 0; i < sizeof addresses; i++) {
            if (HAL_I2C_IsDeviceReady(&hi2c1, addresses[i] << 1, 1, 3) == HAL_OK) {
                address = addresses[i] << 1;
                break;
            }
        }
        if (!address) retry = 50;
        return;
    }
    if (init_step < sizeof init) {
        encode(out, init[init_step], 0);
        if (write_lcd(out, init_step < 4 ? 3 : 6)) init_step++;
        return;
    }
    char line[17] = {0};
    format_line(line);
    if (strcmp(line, previous[row]) != 0) {
        encode(out, row ? 0xC0 : 0x80, 0);
        size_t length = strlen(line);
        for (int i = 0; i < 16; i++)
            encode(out + 6 * (i + 1), i < length ? line[i] : ' ', 1);
        if (!write_lcd(out, sizeof out)) return;
        strcpy(previous[row], line);
    }
    row ^= 1;
}
