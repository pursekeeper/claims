#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. One call of the author's program at n = 23
# inside the standard sandbox (4 GB, 2 CPUs, no network, 10 minutes). Build as the author stated
# (g++ -O2, C++17). The last lines of the program's stderr and the container's peak memory are printed.
set -u
g++ -O2 -std=c++17 -o complement derangements4321_complement.cpp || exit 3
./complement 23 2> stderr.txt; rc=$?
echo "n=23 exit $rc"; tail -n 3 stderr.txt
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
