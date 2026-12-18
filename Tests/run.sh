#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
out="$(mktemp -d)"
trap 'rm -rf "$out"' EXIT
for test in rules ledger combat campaign economy; do
    "${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -pedantic -ISource/SpaceJanitors/Public "Tests/${test}_test.cpp" -o "$out/$test"
    "$out/$test"
done
