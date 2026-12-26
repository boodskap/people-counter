#!/bin/sh
# Checks that need no hardware. Needs g++.
# The radio messages and the payload formatter are tested in the receiver's repository.
set -e
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
# The sketch itself, with stand-ins for the board, the distance sensor and sensor_node.h
cp firmware/people_counter/*.ino firmware/people_counter/*.h "$out"
cp tests/fake_node/*.h tests/test_sketch.cpp "$out"
g++ -std=c++11 -O2 -Wall -Wextra -I"$out" "$out/test_sketch.cpp" -o "$out/sketch"
"$out/sketch"
