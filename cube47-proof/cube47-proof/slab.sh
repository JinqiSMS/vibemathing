#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
options=(-O3 -std=c++20 -fsanitize=signed-integer-overflow -fno-sanitize-recover=all)
for p in weighted_box bxwidth bxrectall bx41 extra_ord extra_Lcheck extra_ring extra_Uverify;do
    g++ "${options[@]}" "$p.cpp" -o "$p"
done
./weighted_box 13 34 2 1 1
bash bxcube.sh
./bxrectall > smalltable
cmp smalltable logs/bxrectall.log
./bxwidth > offsets
cmp offsets logs/bxwidth.log
cat bxrect15.txt bxrect16.txt >bxrect16all.txt
./bx41 > remainder
test ! -s remainder
./extra_ord
./extra_Lcheck 13 3000000 > remainder 2>corner.log
test ! -s remainder
grep '^end 5156 ' corner.log
./extra_ring 12 > remainder 2>ring.log
test ! -s remainder
test "$(grep -c '^done ' ring.log)" = 3
for i in 2 3; do
    ./extra_Uverify "$i" >end.log
    grep "^complete $i " end.log
done
echo 'All 2 x 2 x 1 slab cases excluded.'
