CC = cc
CFLAGS = -std=c89 -Wall -Wextra -pedantic -g

OBJS = main.o scanner.o parser.o ast.o

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: ast.h parser.h scanner.h
scanner.o: chk.h scanner.h
parser.o: ast.h parser.h scanner.h
ast.o: ast.h scanner.h

test: chk
	sh tests/run.sh

clean:
	rm -f chk $(OBJS)

.PHONY: test clean
