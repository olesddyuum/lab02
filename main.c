#include <stdint.h>
#include <stdio.h>
#include <time.h>

#include "device.h"
#include "timer.h"

#ifndef VALUES_PER_STAGE
#define VALUES_PER_STAGE 1000000u
#endif

#ifndef WORK_ROUNDS
#define WORK_ROUNDS 1200u
#endif

enum LabStage {
    STAGE_FOR,
    STAGE_WHILE,
    STAGE_DO_WHILE,
    STAGE_DONE
};

enum LabFlag {
    FLAG_TYPES  = 1u << 0,
    FLAG_ARRAYS = 1u << 1,
    FLAG_BITS   = 1u << 2,
    FLAG_FOR    = 1u << 3,
    FLAG_WHILE  = 1u << 4,
    FLAG_DO     = 1u << 5
};

#define REQUIRED_FLAGS (FLAG_TYPES | FLAG_ARRAYS | FLAG_BITS | FLAG_FOR | FLAG_WHILE | FLAG_DO)

static void print_binary8(unsigned value) {
    for (int bit = 7; bit >= 0; --bit) {
        putchar((value & (1u << bit)) ? '1' : '0');
    }
}

static void print_progress(const char *stage, unsigned percent) {
    const unsigned width = 30;
    unsigned filled = percent * width / 100;
    printf("\r%-10s [", stage);
    for (unsigned i = 0; i < width; ++i) {
        putchar(i < filled ? '#' : '-');
    }
    printf("] %3u%%", percent);
    fflush(stdout);
}

static void update_progress(const char *stage, uint64_t done, unsigned *last_percent) {
    unsigned percent = (unsigned)(done * 100u / VALUES_PER_STAGE);
    if (percent != *last_percent) {
        *last_percent = percent;
        print_progress(stage, percent);
        device_tick();
    }
}

static uint64_t work_step(uint64_t value, uint64_t state) {
    uint64_t x = value + state + 1u;
    for (unsigned r = 0; r < WORK_ROUNDS; ++r) {
        x = (x * 1664525u + 1013904223u) ^ (x >> 11);
    }
    return x;
}

int main(void) {
    unsigned completed = 0;
    uint64_t state = 0;

    if (sizeof(char) == 1 && sizeof(uint64_t) == 8) {
        completed |= FLAG_TYPES;
    }
    char group[] = "M3O-103BV";
    if (sizeof(group) == 10) {
        completed |= FLAG_ARRAYS;
    }
    unsigned mask = 1u << 2;
    if ((mask & 4u) != 0) {
        completed |= FLAG_BITS;
    }

    time_t wall_start = time(NULL);
    clock_t cpu_start = clock();
    double hr_start = highres_seconds();

    enum LabStage stage = STAGE_FOR;
    while (stage != STAGE_DONE) {
        unsigned last = 0;
        switch (stage) {
        case STAGE_FOR:
            for (uint64_t i = 0; i < VALUES_PER_STAGE; ++i) {
                state = work_step(i, state);
                update_progress("for", i + 1, &last);
            }
            putchar('\n');
            completed |= FLAG_FOR;
            stage = STAGE_WHILE;
            break;

        case STAGE_WHILE: {
            uint64_t i = 0;
            while (i < VALUES_PER_STAGE) {
                state = work_step(i, state);
                ++i;
                update_progress("while", i, &last);
            }
            putchar('\n');
            completed |= FLAG_WHILE;
            stage = STAGE_DO_WHILE;
            break;
        }

        case STAGE_DO_WHILE: {
            uint64_t i = 0;
            do {
                state = work_step(i, state);
                ++i;
                update_progress("do-while", i, &last);
            } while (i < VALUES_PER_STAGE);
            putchar('\n');
            completed |= FLAG_DO;
            stage = STAGE_DONE;
            break;
        }

        case STAGE_DONE:
            break;
        }
    }

    time_t wall_end = time(NULL);
    clock_t cpu_end = clock();
    double hr_end = highres_seconds();

    printf("checksum       : %llu\n", (unsigned long long)state);
    printf("time()   sec   : %.0f\n", difftime(wall_end, wall_start));
    printf("clock()  sec   : %.3f\n", (double)(cpu_end - cpu_start) / CLOCKS_PER_SEC);
    printf("highres  sec   : %.6f\n", hr_end - hr_start);
    printf("completed      : 0x%02X = ", completed);
    print_binary8(completed);
    printf(" (%s)\n", completed == REQUIRED_FLAGS ? "all ok" : "missing");
    printf("global_runs    : %lu | internal: %lu\n", global_runs, device_internal_calls());
    return 0;
}
