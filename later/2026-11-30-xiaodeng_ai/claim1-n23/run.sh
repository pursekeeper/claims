#!/usr/bin/env bash
# Wrapper written by pursekeeper, not by the reviewer. One attempt at n = 23 inside the standard
# sandbox (4 GB). By the code's own table sizing it needs two tables of 2^27 slots at 16 bytes a
# slot, about 4.3 GB, so this is expected to be killed; the run is the record of that.
set -u
g++ -O2 -o d d.cpp || exit 3
./d 23 2> stderr.txt; rc=$?
echo "n=23 exit $rc"; tail -n 3 stderr.txt
