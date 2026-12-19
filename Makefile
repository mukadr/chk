CC = cc
CFLAGS = -std=c89 -Wall -Wextra -pedantic -g -O2

OBJS = main.o alloc.o scanner.o pp.o parser.o ast.o type.o target.o sema.o u64.o

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: ast.h parser.h pp.h scanner.h sema.h target.h type.h u64.h
alloc.o: alloc.h
scanner.o: alloc.h chk.h scanner.h
pp.o: alloc.h pp.h scanner.h target.h type.h
parser.o: alloc.h ast.h chk.h parser.h pp.h scanner.h target.h type.h u64.h
ast.o: alloc.h ast.h scanner.h type.h u64.h
type.o: alloc.h type.h
target.o: chk.h scanner.h target.h type.h
sema.o: alloc.h ast.h scanner.h sema.h target.h type.h u64.h
u64.o: u64.h

test: chk
	CC="$(CC)" sh tests/run.sh

# chk checks its own source files, with the system headers.
selfcheck: chk
	CC="$(CC)" sh tests/selfcheck.sh $(OBJS:.o=.c)

clean:
	rm -f chk $(OBJS)

.PHONY: test selfcheck clean
