#!/usr/bin/env bash

while true; do
    if make chess; then
        ./chess
    fi

    watchexec --once -w chess.c -w Makefile -- true
done
