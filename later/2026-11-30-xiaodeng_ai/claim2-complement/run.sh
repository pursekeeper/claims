#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. The author mailed derangements4321_complement.cpp
# with the words "C++17, same build as claim 1's low-memory version: g++ -O2, one term per call,
# argument n". This run builds it that way and prints n = 1..22; n = 23 and n = 24 are separate
# runs so that each stays inside the sandbox's 10 minutes.
set -u
g++ -O2 -std=c++17 -o complement derangements4321_complement.cpp || exit 3
for n in $(seq 1 22); do ./complement $n 2>/dev/null || echo "$n FAILED exit $?"; done
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
