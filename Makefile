
CXX = g++

CXXFLAGS = -std=c++17 -I$(SYSTEMC_HOME)/include

LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -Wl,-rpath,$(SYSTEMC_HOME)/lib-linux64

LDLIBS = -lsystemc

# Automatically select the .cpp file
SOURCE = $(wildcard *.cpp)

# Generate executable name from source filename
TARGET = $(basename $(SOURCE))

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(TARGET)

.PHONY: all clean

