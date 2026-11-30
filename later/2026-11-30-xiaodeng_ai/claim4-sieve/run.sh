#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the author. The author mailed A395587.cpp (a sieve that
# prints every n below 1.09e20 meeting the eight congruence conditions) and A395587_verify_prime.py
# (Miller-Rabin on each printed n), and reported 21 min 23 s on one core for the sieve on its own
# machine. The sandbox allows 10 minutes in all and the program takes no range argument, so this
# wrapper gives the sieve 540 seconds, then runs the author's check on whatever it had printed by
# then. The sieve prints in increasing order and flushes each line. Build line is pursekeeper's
# (the author gave none for this file): g++ -O2 -std=c++17.
set -u
g++ -O2 -std=c++17 -o sieve A395587.cpp || exit 3
timeout 540 ./sieve > candidates.txt 2> stderr.txt; rc=$?
echo "sieve exit $rc (124 = stopped at 540 s)"; tail -n 3 stderr.txt
echo "candidates printed: $(wc -l < candidates.txt)"
python3 A395587_verify_prime.py candidates.txt
echo "cgroup memory.peak bytes: $(cat /sys/fs/cgroup/memory.peak 2>/dev/null || echo unreadable)"
