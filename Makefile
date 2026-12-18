CC = cc
CFLAGS = -std=c89 -Wall -Wextra -pedantic -g

OBJS = main.o scanner.o pp.o parser.o ast.o type.o

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: ast.h parser.h pp.h scanner.h type.h
scanner.o: chk.h scanner.h
pp.o: pp.h scanner.h
parser.o: ast.h parser.h pp.h scanner.h type.h
ast.o: ast.h scanner.h type.h
type.o: type.h

test: chk
	CC="$(CC)" sh tests/run.sh

clean:
	rm -f chk $(OBJS)

.PHONY: test clean
