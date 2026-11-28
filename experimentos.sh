#!/bin/sh
# compila e roda os 6 casos
gcc -O2 -pthread -o prodcons prodcons.c || exit 1

for T in 1 16; do
    echo "== T = $T =="
    ./prodcons 10 10 $T # P = C
    ./prodcons 20 10 $T # P = 2C
    ./prodcons 10 20 $T # C = 2P
done
