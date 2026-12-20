#include "global.h"
#include "traffic_light.h"

enum Mode mode = AUTOMATIC;
enum Field field;
int phase, seconds[FIELD_COUNT] = {5, 3, 2}, draft[FIELD_COUNT], invalid_time;
const char *const phase_name[4] = {"R/G", "R/Y", "G/R", "Y/R"};
static const enum Color colors[4][2] = {{RED,GREEN}, {RED,AMBER}, {GREEN,RED}, {AMBER,RED}};

void phase_apply(int next) {
    phase = next % 4;
    traffic_pair(colors[phase][0], colors[phase][1]);
}
