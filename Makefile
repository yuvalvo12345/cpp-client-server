CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -pthread

.PHONY: all clean
all: build/server build/client

build/server: src/server.cpp src/InventoryManager.cpp src/Item.cpp src/InventoryManager.h src/Item.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/server.cpp src/InventoryManager.cpp src/Item.cpp -o $@

build/client: src/client.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/client.cpp -o $@

clean:
	rm -rf build

.PHONY: test
test: all
	python3 tests/smoke_test.py
