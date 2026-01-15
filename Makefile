CXX := g++
CXXFLAGS := -std=c++20 -Iinclude `pkg-config gtkmm-3.0 --cflags`
LDFLAGS := `pkg-config gtkmm-3.0 --libs` -lcurl -ljsoncpp
TARGET := build/bin/ChatGui

# Automatically find all .cpp files in src/
SRC := $(wildcard src/*.cpp)

# Convert src/foo.cpp → build/foo.o
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))

# Default target
all: $(TARGET)
		./$(TARGET)

# Link
$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

# Compile .cpp → .o in build/
build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure build folder exists
build:
	mkdir -p build/bin

run: $(TARGET)
		./$(TARGET)

# Clean
clean:
	rm -rf build/ $(TARGET)
