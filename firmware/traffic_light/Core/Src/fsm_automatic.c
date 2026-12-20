#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"

static void start_phase(int next) {
    phase_apply(next);
    setTimer(0, 1000 * seconds[(phase % 2) ? AMBER_TIME : GREEN_TIME]);
}

void automatic_start(void) {
    mode = AUTOMATIC;
    start_phase(0);
}

void fsm_automatic_run(void) {
    if (isButtonPressed(MODE_KEY)) {
        mode = MANUAL;
        phase_apply(0);  // Manual starts with road 1 red and road 2 green.
        setTimer(0, 0);
    } else if (timer_flag[0]) {
        start_phase(phase + 1);
    }
}
