#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
cc -O3 -o dfs dfs.c
nice -n 10 ./dfs 13 35
nice -n 10 ./dfs 13 36
nice -n 10 ./dfs 14 43
cc -O3 -o anneal anneal.c -lm
echo "anneal built (full span scan: ./anneal 58 72 200000 60)"
