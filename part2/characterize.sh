#!/bin/bash
# Characterize a Linux RISC-V board (Part 2 of the series)

# Copyright (C) 2026 Embecosm Limited
# Contributor Merlin Warner-Huish <merlin.warner-huish@embecosm.com>

# SPDX-License-Identifier: GPL-3.0-or-later

echo "== Board model"; cat /proc/device-tree/model; echo
echo "== Core vendor"; grep -m1 mvendorid /proc/cpuinfo
echo "== ISA string"; grep -m1 isa /proc/cpuinfo
echo "== CPU"; lscpu
echo "== NUMA"; numactl -H
echo "== Compiler"; gcc --version | head -1
echo "== Compiler macros for rv64gc"
echo | gcc -march=rv64gc -mabi=lp64d -dM -E - | grep riscv
