CXX = g++
CXXFLAGS = -std=c++17 -Wall

SOURCES := $(wildcard *.cpp)

EXEC := $(SOURCES:.cpp=)

all: $(EXEC)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(EXEC)
