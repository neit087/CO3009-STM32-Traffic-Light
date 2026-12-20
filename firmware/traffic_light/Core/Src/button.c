#include "button.h"
#include "main.h"

static GPIO_TypeDef *const ports[] = {BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port};
static const uint16_t pins[] = {BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin};
static uint8_t previous[KEY_COUNT], stable[KEY_COUNT], event[KEY_COUNT], held_ticks[KEY_COUNT];

void button_init(void) {
    for (int i = 0; i < KEY_COUNT; i++) {
        // A key already down at startup must be released before its first event.
        stable[i] = HAL_GPIO_ReadPin(ports[i], pins[i]) == GPIO_PIN_RESET;
        previous[i] = stable[i];
        held_ticks[i] = event[i] = 0;
    }
}

void button_reading(void) {
    for (int i = 0; i < KEY_COUNT; i++) {
        uint8_t pressed = HAL_GPIO_ReadPin(ports[i], pins[i]) == GPIO_PIN_RESET;
        event[i] = pressed && previous[i] && !stable[i];
        if (pressed == previous[i]) stable[i] = pressed;
        previous[i] = pressed;
        if (!stable[i]) held_ticks[i] = 0;
        else if (held_ticks[i] < 100) held_ticks[i]++;
    }
}

int isButtonPressed(int key) { return event[key]; }
int button_held(int key) { return held_ticks[key] == 100; }
