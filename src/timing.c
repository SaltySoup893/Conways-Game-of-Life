#include "../include/timing.h"
#include <time.h>

float get_current_ms() { return (float)clock() * 1000 / CLOCKS_PER_SEC; }
