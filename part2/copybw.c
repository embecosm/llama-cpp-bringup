// Memory copy bandwidth test (Part 2 of the series)

// Copyright (C) 2026 Embecosm Limited
// Contributor Merlin Warner-Huish <merlin.warner-huish@embecosm.com>

// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define SIZE (512UL * 1024 * 1024)

int main(void) {
    char *src = malloc(SIZE), *dst = malloc(SIZE);
    memset(src, 1, SIZE); memset(dst, 0, SIZE);
    long sum = 0;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (int r = 0; r < 10; r++) {
        src[r * 4096] = r;
        memcpy(dst, src, SIZE);
        sum += dst[r * 4096];
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double s = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;

    printf("%.2f GB/s (check %ld)\n", 2.0 * 10 * SIZE / s / 1e9, sum);

    return 0;
}
