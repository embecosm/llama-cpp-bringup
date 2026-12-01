# Part 2: Characterizing the system

This folder has the commands and test programs from Part 2. They show what
the board reports about itself, how its memory behaves, and why code built
for standard RISC-V vectors won't run on it.

## characterize.sh

Prints the main facts about a Linux RISC-V board in one go: what the board
says it is, who designed its cores, which instruction set extensions it
reports, how its cores and memory are laid out, and what the default
compiler targets.

    ./characterize.sh

It needs `numactl`. On Fedora, install it with `sudo dnf install numactl`.

## copybw.c: memory copy test

Copies a 512 MB block of memory ten times and reports the speed in GB/s.
The figure counts bytes both read and written.

Build it:

    gcc -O2 copybw.c -o copybw

Run it on one core, with the memory placed on each NUMA node in turn:

    for node in 0 1 2 3; do numactl --cpunodebind=0 --membind=$node ./copybw; done

Run it on eight of node 0's cores at once (add the eight results together
for the total):

    for c in 0 1 2 3 4 5 6 7; do numactl --physcpubind=$c --membind=0 ./copybw & done; wait

## add.c: standard vector code on an XTheadVector core

A small program that adds two arrays. Built for standard RISC-V vectors
(RVV 1.0), it stops with "Illegal instruction" on the C920, as the
C920's vector unit follows an earlier draft of the standard.

You need a GCC that can turn the loop into RVV 1.0 vector code. We used
GCC 15; the board's GCC 13 does not do this by default.

    gcc -O3 -march=rv64gc  -mabi=lp64d add.c -o add-scalar
    gcc -O3 -march=rv64gcv -mabi=lp64d add.c -o add-rvv1
    ./add-scalar     # prints c[10] = 30.000000
    ./add-rvv1       # stops with "Illegal instruction"

## results

The output from our board, as used in the post.

| File | What it shows |
|---|---|
| os.txt | Operating system version |
| model.txt | What the board says it is |
| vendor.txt | Who designed the cores |
| isa.txt | Instruction set extensions the cores report |
| lscpu.txt | CPU details |
| memory.txt | Total memory |
| numa.txt | NUMA layout and distance table |
| memory-placement.txt | Memory copy test, one core, two runs |
| memory-placement-8cores.txt | Memory copy test, eight cores |
| illegal-instruction.txt | add.c built for RVV 1.0, running on the C920 |
| system-gcc.txt | System compiler version (GCC 13.1.1) |
| system-gcc-macros.txt | What GCC 13 defines for `-march=rv64gc` |
| system-gcc-xtheadvector.txt | What GCC 13 defines for `-march=rv64gc_xtheadvector` |
| gcc15-xtheadvector.txt | What GCC 15 defines for `-march=rv64gc_xtheadvector` |