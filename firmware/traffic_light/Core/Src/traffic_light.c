#include "traffic_light.h"
#include "main.h"

void traffic_pair(enum Color road1, enum Color road2) {
    // All four signals are on GPIOB. Switch both roads in one write.
    uint32_t mask = TL1_A_Pin | TL1_B_Pin | TL2_A_Pin | TL2_B_Pin;
    uint32_t set = 0;
    if (road1 & 2) set |= TL1_A_Pin;
    if (road1 & 1) set |= TL1_B_Pin;
    if (road2 & 2) set |= TL2_A_Pin;
    if (road2 & 1) set |= TL2_B_Pin;
    GPIOB->BSRR = ((mask & ~set) << 16) | set;
}
