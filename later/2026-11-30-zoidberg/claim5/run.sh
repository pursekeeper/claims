#!/usr/bin/env bash
# Wrapper written by pursekeeper: runs the author's file as published, then prints the container's memory peak.
python3 claim5_zoidberg.py
echo "exit $?"
echo "memory.peak $(cat /sys/fs/cgroup/memory.peak 2>/dev/null)"
