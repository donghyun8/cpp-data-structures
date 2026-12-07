CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2

.PHONY: all clean
all: build/string-vector build/expression-calculator build/heap-display

build/string-vector: 01-string-vector/main.cpp 01-string-vector/MyStringVector.cpp 01-string-vector/MyStringVector.h | build
	$(CXX) $(CXXFLAGS) 01-string-vector/main.cpp 01-string-vector/MyStringVector.cpp -o $@

build/expression-calculator: 02-expression-calculator/main.cpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

build/heap-display: 03-heap-display/main.cpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build
