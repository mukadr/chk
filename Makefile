CC = cc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g

OBJS = main.o scanner.o parser.o

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: parser.h
scanner.o: chk.h scanner.h
parser.o: parser.h scanner.h

test: chk
	sh tests/run.sh

clean:
	rm -f chk $(OBJS)

.PHONY: test clean
