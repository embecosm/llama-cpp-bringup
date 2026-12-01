// Illegal instruction demo: RVV 1.0 code on an XTheadVector core (Part 2 of the series)

// Copyright (C) 2026 Embecosm Limited
// Contributor Merlin Warner-Huish <merlin.warner-huish@embecosm.com>

// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdio.h>
#define N 1024
float a[N], b[N], c[N];
int main(void) {
    for (int i = 0; i < N; i++) { a[i] = i; b[i] = 2 * i; }
    for (int i = 0; i < N; i++) c[i] = a[i] + b[i];

    printf("c[10] = %f\n", c[10]);
    
    return 0;
}
