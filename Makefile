# Makefile for Signals Lab
# Usage:
#   make signal1      ; ./signal1
#   make signal2      ; ./signal2  (Ctrl-C to stop)
#   make timer        ; ./timer    (Ctrl-C prints total seconds)
#   make run1/run2/run_timer
#   make clean

CC      := gcc
CFLAGS  := -std=c99 -Wall -Wextra -O2

.PHONY: all clean run1 run2 run_timer

all: signal1 signal2 timer

signal1: signal1.c
	$(CC) $(CFLAGS) $< -o $@

signal2: signal2.c
	$(CC) $(CFLAGS) $< -o $@

timer: timer.c
	$(CC) $(CFLAGS) $< -o $@

run1: signal1
	./signal1

run2: signal2
	./signal2

run_timer: timer
	./timer

clean:
	rm -f signal1 signal2 timer *.o
