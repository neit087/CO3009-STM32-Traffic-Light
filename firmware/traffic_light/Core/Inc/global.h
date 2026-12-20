#pragma once
enum Mode { AUTOMATIC, MANUAL, TUNING };
enum Field { RED_TIME, GREEN_TIME, AMBER_TIME, FIELD_COUNT };
extern enum Mode mode;
extern enum Field field;
extern int phase, seconds[FIELD_COUNT], draft[FIELD_COUNT], invalid_time;
extern const char *const phase_name[4];
void phase_apply(int next);
