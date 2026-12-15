#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p Mac/Build
for test in Run Controls Heights Intro Integration; do
  clang++ -O2 -Wall -Wextra -Wshadow -Werror -std=c++20 "Tests/$test.cpp" -o "Mac/Build/$test"
  "Mac/Build/$test"
done
