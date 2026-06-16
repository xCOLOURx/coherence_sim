# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude

# Find all .cpp files in the src directory
SRCS = $(wildcard src/*.cpp)

# Create a list of object files from the source files
OBJS = $(SRCS:.cpp=.o)

# The final executable name
TARGET = coherence

# Default command: build the executable
all: $(TARGET)

# Link all the object files together into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Rule for compiling a .cpp file into a .o object file
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Command to clean up build files
clean:
	rm -f $(OBJS) $(TARGET)