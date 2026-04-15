
CC        := gcc
CXX       := g++
RUSTC     := rustc
CFLAGS    := -Wall -Werror -g
CXXFLAGS  := -Wall -Werror -g
RUSTFLAGS := -g

.PHONY: all clean

all: mainc mainr

mainc: main.o helper.o
	$(CXX) $(CXXFLAGS) -o $@ $^

mainr: main.rs
	$(RUSTC) $(RUSTFLAGS) -o $@ $<

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $<

helper.o: helper.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	@rm -f *.o *.pdb mainr mainc
