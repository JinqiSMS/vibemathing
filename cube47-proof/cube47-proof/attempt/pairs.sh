#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
options=(-O3 -std=c++20 -fsanitize=signed-integer-overflow -fno-sanitize-recover=all)
for f in getcases work with quick next comp; do
    g++ "${options[@]}" "$f.cpp" -o "$f"
done
for arg in '4 9' '10 12' '13 13' '14 14' '15 15'; do
    set -- $arg
    ./getcases "$1" "$2" <../db19.txt >"cases$1" 2>"stats$1"
done
cat cases10 cases13 cases14 cases15 cases4 > allc
test "$(wc -l <allc)" = 285507
test "$(awk '$4>4 {n++}END{print n}' allc)" = 279105
awk '$6<1||$6>41 {exit 1}' allc
parts(){
   local program="$1" groups="$2" depth="$3" low="$4" high="$5" input="$6" out="$7"
   shift 7
   local jobs="${JOBS:-1}"
   local -a ids=()
   local i
   for ((i=0; i<groups; i++)); do
       "./$program" "$groups" "$i" "$depth" "$low" "$high" "$input" "$@" >"$out.$i" 2>"$out.$i.log" &
       ids+=("$!")
       if ((${#ids[@]}>=jobs || i+1==groups)); then
           for pid in "${ids[@]}"; do wait "$pid"; done
           ids=()
       fi
   done
   : > "$out"
   for ((i=0; i<groups; i++));do
       grep '^Done' "$out.$i.log"
       cat "$out.$i" >>"$out"
   done
}
parts work 5 8 1 28 allc small8
parts work 1 8 29 41 allc big8
test "$(wc -l <small8)" = 22643
test "$(wc -l <big8)" = 11713
awk '$6<20 {exit 1}' small8
parts quick 4 9 20 41 small8 small9
parts with 1 9 29 41 big8 big9
test "$(wc -l <small9)" = 609
test "$(wc -l <big9)" = 7056
parts next 1 10 20 41 small9 small10
parts next 4 10 20 41 big9 big10
# w=4 has its own independent proof.
cat small10 big10 | awk '$4!=4' > us10
cmp us10 ../logs/last240.txt
parts comp 4 13 20 41 us10 final 7000000
test ! -s final
echo 'All pairs with minimum face weight 6 through 15 excluded.'
