CXX = g++
CXXFLAGS = -Wall -Wextra
CPPFLAGS = -I$(shell pg_config --includedir)
LDLIBS = -lpq
TARGET = LABA6
SOURCES = main.cpp $(wildcard src/*.cpp)
HEADERS = $(wildcard headers/*.h headers/*.hpp)

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(TARGET)

.PHONY: all clean
