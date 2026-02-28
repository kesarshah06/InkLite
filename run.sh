#!/usr/bin/env bash
set -e
rm -rf build
mkdir build && cd build
PREFIX=""
[ -d /opt/homebrew/opt/qt ] && PREFIX=/opt/homebrew/opt/qt
[ -d /usr/local/opt/qt ] && PREFIX=/usr/local/opt/qt
[ -d /usr/lib/x86_64-linux-gnu/cmake/Qt6 ] && PREFIX=/usr
[ -n "$PREFIX" ] && cmake .. -DCMAKE_PREFIX_PATH="$PREFIX" || cmake ..
cmake --build .
./vector_editor
