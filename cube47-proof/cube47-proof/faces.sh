#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=c++20 -O3 -fsanitize=signed-integer-overflow -fno-sanitize-recover=all faces.cpp -o faces
./faces 17 17 17 9 1 0 1 9152 < first.txt > pending17.txt
test ! -s pending17.txt
./faces 16 16 17 9 1 0 1 9152 < first.txt > pending16.txt
: > unresolved.txt
while read -r i rest; do
  ./faces 16 16 17 10 1 0 "$i" "$i" < first.txt > retry.txt
  if [[ -s retry.txt ]]; then
    ./faces 16 16 17 11 1 0 "$i" "$i" < first.txt >> unresolved.txt
  fi
done < pending16.txt
test ! -s unresolved.txt
echo "No tiling found with minimum face weight 16 or 17. Smaller weights are outside this test."
