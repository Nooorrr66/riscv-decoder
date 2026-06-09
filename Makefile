CC=gcc

CFLAGS=-Wall -Wextra -std=c11 -Iinclude

SRC=$(wildcard src/*.c)

TARGET=bin/riscv-decoder

all:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf bin build *.o

debug:
	$(CC) $(CFLAGS) -g $(SRC) -o $(TARGET)

valgrind:
	valgrind ./$(TARGET)

test:
	./$(TARGET) test/programs/r_type.hex
