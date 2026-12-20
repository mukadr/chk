CC = cc
CFLAGS = -std=c89 -Wall -Wextra -pedantic -g -O2

OBJS = main.o alloc.o builtins.o scanner.o pp.o parser.o ast.o type.o target.o sema.o u64.o
HDRS = alloc.h ast.h builtins.h chk.h options.h parser.h pp.h scanner.h sema.h target.h type.h u64.h

# Clang, for make msan: MemorySanitizer is Clang's.
MSAN_CC = clang

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: alloc.h ast.h chk.h options.h parser.h pp.h scanner.h sema.h target.h type.h u64.h
alloc.o: alloc.h
builtins.o: builtins.h chk.h
scanner.o: alloc.h chk.h scanner.h
pp.o: alloc.h builtins.h chk.h options.h pp.h scanner.h target.h type.h
parser.o: alloc.h ast.h chk.h options.h parser.h pp.h scanner.h target.h type.h u64.h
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

# chk built with Clang's MemorySanitizer, which reports a read of memory that was never set.
chk-msan: $(OBJS:.o=.c) $(HDRS)
	$(MSAN_CC) -std=c89 -g -O1 -fsanitize=memory -fsanitize-memory-track-origins -o $@ $(OBJS:.o=.c)

# The corpus and chk's own source files, run through chk-msan.
msan: chk-msan
	CC="$(CC)" sh tests/msan.sh $(OBJS:.o=.c)

clean:
	rm -f chk chk-msan $(OBJS)

.PHONY: test selfcheck msan clean
