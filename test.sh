#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
c++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror planner.cpp -o "$tmp/tile-plan"
plan() { "$tmp/tile-plan" "$@"; }
plan 2450 1820 600 300 3 8 10 70 > "$tmp/demo"
test "$(wc -l < "$tmp/demo")" -eq 9
awk -F '\t' '$1=="normal"&&$2=="edge-edge"&&$5==600&&$6==38&&$8==2&&$9==24&&$10==11&&$11==2&&$12==5&&$13=="sliver"{n++} END{exit !(n==1)}' "$tmp/demo"
awk -F '\t' '$1=="normal"&&$2=="center-center"&&$5==319&&$6==319&&$7==151&&$8==151&&$13=="ok"{n++} END{exit !(n==1)}' "$tmp/demo"
plan 602 300 600 300 3 8 0 0 | grep -q 'edge-in-joint'
plan 300 300 300 300 2 8 0 0 > "$tmp/tiny"
test "$(wc -l < "$tmp/tiny")" -eq 5
awk -F '\t' '$9==1&&$10==0&&$12==1 {n++} END{exit !(n==4)}' "$tmp/tiny"
if plan 10 10 5 4 4 8 20 70 > "$tmp/bad" 2>/dev/null; then exit 1; fi
test ! -s "$tmp/bad"
echo '8 CLI assertions passed'
