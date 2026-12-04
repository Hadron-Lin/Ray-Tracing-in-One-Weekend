CXX := g++
CXXFLAGS := -std=c++17 -O3 -Wall -Iinclude

.PHONY: run test clean

run: build/main
	./build/main > build/image.ppm

test: build/test
	./build/test

build/main: src/main.cc $(wildcard include/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

build/test: src/test.cc $(wildcard include/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build

