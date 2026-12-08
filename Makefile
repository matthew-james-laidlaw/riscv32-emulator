CXX = g++
CXXFLAGS = -g -O0 --std=c++23 -Wall -Wextra -Werror -Iextern/doctest -Isrc
BINARY_DIR = build
TARGET = riscv32-emulator
SOURCES = tests/test_main.cpp tests/test_device.cpp tests/test_bus.cpp tests/test_interval_map.cpp

all: riscv32-emulator

riscv32-emulator:
	mkdir -p $(BINARY_DIR)
	g++ -o $(BINARY_DIR)/$(TARGET) $(CXXFLAGS) $(SOURCES)

run: riscv32-emulator
	./$(BINARY_DIR)/$(TARGET)

clean:
	rm -rf $(BINARY_DIR)

.PHONY: all riscv32-emulator clean

