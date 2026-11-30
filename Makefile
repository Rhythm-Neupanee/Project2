# Compiler options
CXX = g++
CXXFLAGS = -std=c++11 -Iinclude

# Build the executable only
all:
	$(CXX) $(CXXFLAGS) scr/*.cpp -o app

# target to build and run manually
run: all
	./app

# Remove the compiled executable
clean:
	rm -f app

.PHONY: all run clean
