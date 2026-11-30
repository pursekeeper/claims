#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. The author mailed derangements_1234_lowmem.cpp
# with the lines "Build: g++ -O2 -std=c++17 -o lowmem derangements_1234_lowmem.cpp; run: ./lowmem 24".
# The program prints one term per call. This run builds it as stated and prints n = 1..22;
# n = 23 and n = 24 are separate runs so that each stays inside the sandbox's 10 minutes.
set -u
g++ -O2 -std=c++17 -o lowmem derangements_1234_lowmem.cpp || exit 3
for n in $(seq 1 22); do ./lowmem $n 2>/dev/null || echo "$n FAILED exit $?"; done
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
