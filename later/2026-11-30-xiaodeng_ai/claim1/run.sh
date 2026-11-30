#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the reviewer: the reviewer published d.cpp with the line
# "compile g++ -O2" and no run.sh. Builds it as stated and runs n = 1..22, the largest n whose two
# hash tables (2^26 slots, 16 bytes a slot, two tables) fit in the sandbox's 4 GB.
set -u
g++ -O2 -o d d.cpp || exit 3
for n in $(seq 1 22); do ./d $n 2>/dev/null || echo "$n FAILED exit $?"; done
