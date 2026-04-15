
CC        := gcc
CXX       := g++
RUSTC     := rustc
CFLAGS    := -Wall -g
CXXFLAGS  := -Wall -g
RUSTFLAGS := -g

.PHONY: all clean

all: mainc mainr

mainc: main.o helper.o
	$(CXX) $(CXXFLAGS) -o $@ $^
	@mv $@.exe $@

mainr: main.rs
	$(RUSTC) $(RUSTFLAGS) -o $@ $<

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

helper.o: helper.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	@rm -f *.o *.pdb mainr mainc main_rs.exe
