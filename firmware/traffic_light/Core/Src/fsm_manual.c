#include "fsm_manual.h"
#include "button.h"
#include "global.h"
#include "fsm_tuning.h"

void fsm_manual_run(void) {
    if (isButtonPressed(MODE_KEY)) tuning_start();
    else if (isButtonPressed(NEXT_KEY) || isButtonPressed(UP_KEY) || isButtonPressed(DOWN_KEY)) {
        phase_apply(phase + 1);
    }
}
