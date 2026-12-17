#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
out="$(mktemp -d)"
trap 'rm -rf "$out"' EXIT
"${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -pedantic -ISource/SpaceJanitors/Public Tests/rules_test.cpp -o "$out/rules"
"$out/rules"
