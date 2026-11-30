#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. One call of the author's low-memory program
# at n = 24 inside the standard sandbox (4 GB, 2 CPUs, no network, 10 minutes). Build line as the
# author gave it. The last lines of the program's stderr and the container's peak memory are printed.
set -u
g++ -O2 -std=c++17 -o lowmem derangements_1234_lowmem.cpp || exit 3
./lowmem 24 2> stderr.txt; rc=$?
echo "n=24 exit $rc"; tail -n 3 stderr.txt
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
