#!/usr/bin/env bash
set -e
g++ -std=c++20 -O3 -fsanitize=signed-integer-overflow -fno-sanitize-recover=all bxcube.cpp -o bxcube
for arg in "4 5 10 7 1 0 12" "4 7 11 8 1 0 19" "4 10 13 9 1 0 26" "4 12 16 11 1 0 33" "4 14 19 11 1 0 40"; do
 ./bxcube $arg <db19.txt >bxK.tmp
 test ! -s bxK.tmp
done
