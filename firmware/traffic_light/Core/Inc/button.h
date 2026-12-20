#pragma once
enum { MODE_KEY, NEXT_KEY, UP_KEY, DOWN_KEY, KEY_COUNT };
void button_init(void);
void button_reading(void);
int isButtonPressed(int key);
int button_held(int key);
