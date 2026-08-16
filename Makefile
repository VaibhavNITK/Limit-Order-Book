CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O3 -Iinclude

SRC = src/OrderBook.cpp
OBJ = build/OrderBook.o

all: build/lob_demo build/test_order_book

build:
	mkdir -p build

$(OBJ): $(SRC) | build
	$(CXX) $(CXXFLAGS) -c $(SRC) -o $(OBJ)

build/lob_demo: src/main.cpp $(OBJ) | build
	$(CXX) $(CXXFLAGS) src/main.cpp $(OBJ) -o build/lob_demo

build/test_order_book: tests/test_order_book.cpp $(OBJ) | build
	$(CXX) $(CXXFLAGS) tests/test_order_book.cpp $(OBJ) -o build/test_order_book

run-tests: build/test_order_book
	./build/test_order_book

run-demo: build/lob_demo
	./build/lob_demo

clean:
	rm -rf build

.PHONY: all clean run-tests run-demo
