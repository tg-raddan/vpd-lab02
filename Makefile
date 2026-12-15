CC = gcc
CXX = g++
WARN = -Wall -Wextra -Wpedantic
CFLAGS = -std=c17 $(WARN) -O2
OBJECTS = main.o device.o timer.o
SOURCES = main.c device.c timer.c

.PHONY: all run quick types-demo dialects stages compare debug clean
all: lab2 types range

lab2: $(OBJECTS)
	$(CC) $^ -o $@

main.o: main.c device.h timer.h
device.o: device.c device.h
timer.o: timer.c timer.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

types: types.c
	$(CC) $(CFLAGS) $< -o $@

range: range.cpp
	$(CXX) -std=c++17 $(WARN) $< -o $@

quick: lab2
	./lab2 --quick < demo_input.txt

run: lab2
	./lab2 < demo_input.txt

types-demo: types range
	./types
	./range

debug:
	$(CC) -std=c17 $(WARN) -O0 -g -DDEBUG $(SOURCES) -o lab2_debug
	./lab2_debug --quick < demo_input.txt

stages:
	mkdir -p steps
	$(CC) -std=c17 -E main.c -o steps/main.i
	$(CC) -std=c17 -S steps/main.i -o steps/main.s
	$(CC) -c steps/main.s -o steps/main.o
	$(CC) -std=c17 -c device.c -o steps/device.o
	$(CC) -std=c17 -c timer.c -o steps/timer.o
	$(CC) steps/main.o steps/device.o steps/timer.o -o steps/manual

dialects:
	@set -e; for std in c90 c99 c11 c17 c23; do \
	  echo "===== $$std ====="; \
	  $(CC) -std=$$std $(WARN) -pedantic-errors -DTRY_C23_AUTO dialects.c -o dialect_$$std; \
	  ./dialect_$$std; \
	done

compare:
	@set -e; for opt in 0 2; do \
	  $(CC) -std=c17 $(WARN) -O$$opt $(SOURCES) -o lab2_O$$opt; \
	  for n in 1 2 3; do \
	    echo "===== -O$$opt run $$n ====="; \
	    ./lab2_O$$opt < demo_input.txt; \
	  done; \
	done

clean:
	rm -f $(OBJECTS) lab2 types range lab2_O0 lab2_O2 lab2_debug dialect_c90 dialect_c99 dialect_c11 dialect_c17 dialect_c23
	rm -rf steps build
