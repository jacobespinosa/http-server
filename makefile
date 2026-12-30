# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g -Iinclude

# Output executable name
TARGET = server

# Source and object files
SRCS = $(wildcard src/*.cpp src/utils/*.cpp)
OBJS = $(SRCS:.cpp=.o)

# Default rule: builds the executable
all: $(TARGET)

# Link object files into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# Compile each .cpp file into a .o object file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Remove generated build files
clean:
	rm -f $(OBJS) $(TARGET)