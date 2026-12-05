SYSTEMC_HOME ?= $(firstword $(wildcard \
/usr/local/systemc-3.0.2 /opt/systemc-2.3.3 /usr/local/systemc) /opt/systemc-2.3.3)
SC_LIBDIR := $(firstword $(wildcard \
$(SYSTEMC_HOME)/lib $(SYSTEMC_HOME)/lib64 $(SYSTEMC_HOME)/lib-linux64))

CXX	= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I$(SYSTEMC_HOME)/include
LDFLAGS = -L$(SC_LIBDIR) -lsystemc -Wl,-rpath,$(SC_LIBDIR)
SRC ?= hello.cpp
run: sim
	./sim
sim: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o sim $(LDFLAGS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o sim $(LDFLAGS)
	./sim
clean:
	rm -f sim *.vcd
.PHONY: run clean
