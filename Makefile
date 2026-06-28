CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude
DEBUG_FLAGS = -g -Wall -Wextra -std=c11 -Iinclude

SRC = src/main.c \
      src/decoder.c \
      src/memory.c

TARGET = bin/riscv-decoder

all:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

debug:
	mkdir -p bin
	$(CC) $(DEBUG_FLAGS) $(SRC) -o $(TARGET)

test: all
	@echo "========== R-TYPE =========="
	./$(TARGET) test/programs/r_type.hex

	@echo ""
	@echo "========== I-TYPE =========="
	./$(TARGET) test/programs/i_type.hex

	@echo ""
	@echo "========== LOAD =========="
	./$(TARGET) test/programs/load.hex

	@echo ""
	@echo "========== STORE =========="
	./$(TARGET) test/programs/store.hex

	@echo ""
	@echo "========== BRANCH =========="
	./$(TARGET) test/programs/branch.hex

	@echo ""
	@echo "========== U-TYPE =========="
	./$(TARGET) test/programs/u_type.hex

	@echo ""
	@echo "========== J-TYPE =========="
	./$(TARGET) test/programs/j_type.hex

	@echo ""
	@echo "========== JALR =========="
	./$(TARGET) test/programs/jalr.hex

valgrind: debug
	valgrind --leak-check=full ./$(TARGET) test/programs/r_type.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/i_type.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/load.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/store.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/branch.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/u_type.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/j_type.hex
	valgrind --leak-check=full ./$(TARGET) test/programs/jalr.hex

clean:
	rm -rf bin build *.o
