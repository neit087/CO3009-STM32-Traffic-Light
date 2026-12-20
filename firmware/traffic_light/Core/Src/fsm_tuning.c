#include "fsm_tuning.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "fsm_automatic.h"
#include <string.h>

static void select_field(enum Field next) {
    static const enum Color colors[FIELD_COUNT] = {
        [RED_TIME] = RED, [GREEN_TIME] = GREEN, [AMBER_TIME] = AMBER
    };
    field = next;
    traffic_pair(colors[field], RED);
}

void tuning_start(void) {
    mode = TUNING;
    select_field(RED_TIME);
    invalid_time = 0;
    memcpy(draft, seconds, sizeof draft);

}

void fsm_tuning_run(void) {
    if (isButtonPressed(MODE_KEY)) {
        invalid_time = draft[RED_TIME] != draft[GREEN_TIME] + draft[AMBER_TIME];
        if (!invalid_time) {
            memcpy(seconds, draft, sizeof draft);
            automatic_start();
        }
    } else if (isButtonPressed(NEXT_KEY)) {
        select_field((field + 1) % FIELD_COUNT);
    } else if (isButtonPressed(UP_KEY) && draft[field] < 99) {
        draft[field]++;
        invalid_time = 0;
    } else if (isButtonPressed(DOWN_KEY) && draft[field] > 1) {
        draft[field]--;
        invalid_time = 0;
    }
}
