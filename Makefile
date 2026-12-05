CC = cc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g

OBJS = main.o

chk: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

test: chk
	sh tests/run.sh

clean:
	rm -f chk $(OBJS)

.PHONY: test clean
