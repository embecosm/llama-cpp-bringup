# Bringing up LLaMA.cpp on a new architecture

This repository holds the code and results that go with the blog series
*Howto: Bringing up LLaMA.cpp on a New Architecture*. Each post has its own
folder, so you can run what we ran and compare your results with ours.

## Posts

| Part | Topic | Code |
|---|---|---|
| 1 | [Overview](https://embecosm.com/2026/11/23/howto-bringing-up-llama-cpp-on-a-new-architecture-part-1/) | No code |
| 2 | [Characterizing the system](https://embecosm.com/2026/12/07/howto-bringing-up-llama-cpp-on-a-new-architecture-part-2/) | [part2](part2/) |

## Our platform

- Milk-V Pioneer with a Sophgo SG2042 processor
  (64 T-Head XuanTie C920 cores, with the XTheadVector vector unit)
- Fedora 38, with GCC 13.1.1 as the system compiler

## Finding the version used in a post

Each post's code is tagged (`part2`, `part3`, ...). Links in a post point to
that tag, so they always show the files as they were when the post was
published, even after later parts are added.