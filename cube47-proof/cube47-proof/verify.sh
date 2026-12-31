#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ "${1:-}" != "--use-tables" ]]; then bash tables.sh; fi
test "$(wc -l <db19.txt)" = 53937
head -n 9152 db19.txt | cmp first.txt -
test "$(wc -l <bxrect15.txt)" = 1466
test "$(wc -l <bxrect16.txt)" = 2111
test "$(wc -l <bxrect17.txt)" = 5168
bash faces.sh
bash attempt/pairs.sh
bash slab.sh
echo '47 cubes excluded. No unresolved branches.'
