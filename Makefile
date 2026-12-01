CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic -pthread
TARGET = LR4
SOURCES = main.cpp $(wildcard src/*.cpp)

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard headers/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
