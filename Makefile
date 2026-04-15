
all: mainc mainr

mainc: main.o helper.o
	g++ -o mainc main.o helper.o -Wall -Werror -g

mainr: main.rs
	rustc -g main.rs -o mainr

main.o: main.c
	gcc -Wall -Werror -g -c main.c

helper.o: helper.cpp
	gcc -Wall -Werror -g -c helper.cpp

clean:
	@rm -rf *.o *.pdb mainr mainc

.PHONY: clean
