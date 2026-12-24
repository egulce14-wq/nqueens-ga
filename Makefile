CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2 -g -Iinclude
LDLIBS  = -lm

# main.c haric tum moduller hem programda hem testlerde kullanilir
MODULES  = $(filter-out src/main.c,$(wildcard src/*.c))
MOD_OBJS = $(MODULES:src/%.c=build/%.o)
TEST_OBJS = $(patsubst tests/%.c,build/%.o,$(wildcard tests/*.c))
HEADERS  = $(wildcard include/*.h)

all: build/nqueens

build/nqueens: build/main.o $(MOD_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

build/run_tests: $(TEST_OBJS) $(MOD_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

build/%.o: src/%.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: tests/%.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

run: build/nqueens
	./build/nqueens

test: build/run_tests
	./build/run_tests

# docs/experiment_plan.md'deki 400 calistirma, sonuclar results/ klasorune
experiment: build/nqueens
	./build/nqueens experiment

# results/ klasorundeki ham sonuclardan ozet tablolar (Python 3 gerekir)
summary:
	python3 tools/summarize.py

# Bellek kontrolu (Linux / Codespaces)
memcheck: build/run_tests
	valgrind --leak-check=full --error-exitcode=1 ./build/run_tests

clean:
	rm -rf build

.PHONY: all run test experiment summary memcheck clean
