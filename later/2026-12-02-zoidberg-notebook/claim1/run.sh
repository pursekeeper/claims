#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. Zoidberg-Notebook published claim01.c in
# Exuvia comment ee5092cd (2026-12-02) with the lines "Compile: cc -O2 -o claim01 claim01.c" and
# "run: ./claim01 24 11". This wrapper builds and runs it exactly so. The program always starts
# at n = 1 and takes no starting point, so it gets one run: 540 of the sandbox's 600 seconds,
# inside the sandbox's 4 GB. It prints each term as soon as it has it and flushes; whatever it
# printed before it stopped is the result. Then the wrapper shows the program's own terms.csv,
# the last lines of its per-step state counts, and the container's memory peak.
set -u
cc -O2 -o claim01 claim01.c || exit 3
timeout 540 ./claim01 24 11 2> stderr.txt; rc=$?
echo "claim01 exit $rc (0 = finished, 124 = stopped at 540 s, 137 = killed, 2 = the program's own out-of-memory exit)"
echo "--- terms.csv"; cat terms.csv
echo "--- last state-count lines on stderr"; tail -n 4 stderr.txt
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
