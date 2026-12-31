#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export LC_ALL=C
options=(-O3 -std=c++20 -fsanitize=signed-integer-overflow -fno-sanitize-recover=all)
g++ "${options[@]}" mkall.cpp -o mkall
./mkall > regenerated 2> mkall.log
sort regenerated >sorted
sort db19.txt | cmp sorted -
head -n 9152 db19.txt | cmp first.txt -
g++ "${options[@]}" bxmkr.cpp -o bxmkr
for m in 15 16 17; do
    low=$m
    if (( m == 15 )); then low=4; fi
    ./bxmkr "$m" "$low" >rectangles 2>"r$m.log"
    sort rectangles >sorted
    sort "bxrect$m.txt" | cmp sorted -
done
echo 'All tables regenerated and checked.'
