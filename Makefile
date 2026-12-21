CC ?= gcc
CFLAGS ?= -std=c11 -g -Wall -Wextra -Werror -O2 -Iinclude

ifeq ($(OS),Windows_NT)
	EXE := .exe
	RM := del /Q
else
	EXE :=
	RM := rm -f
endif

TARGET := x86vm$(EXE)
TEST_BIN := test_cpu$(EXE)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): src/main.c src/cpu.c include/cpu.h include/parser.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/cpu.c src/parser.c

$(TEST_BIN): tests/test_cpu.c src/cpu.c include/cpu.h include/parser.h
	$(CC) $(CFLAGS) -o $@ tests/test_cpu.c src/cpu.c src/parser.c

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	$(RM) $(TARGET) $(TEST_BIN)
