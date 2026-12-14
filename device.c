#include "device.h"

unsigned long global_runs = 0;      /* видна из других файлов через extern */
static unsigned long internal = 0;  /* заперта только внутри device.c */

void device_tick(void) {
    static unsigned long calls = 0; /* живёт всю программу, видна только в device_tick */
    ++global_runs;
    ++calls;
    internal = calls;
}

unsigned long device_internal_calls(void) {
    return internal;
}
