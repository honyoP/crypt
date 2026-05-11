#!/bin/sh

rm -Rf build/
mkdir build/
cmake -B build
cmake --build build
