#include <stdio.h>
#include <stdlib.h>
#include "alloc.h"

/*
 * A bump allocator. It takes memory from the system a block at a time, and
 * hands it out by moving a pointer forward through the block. When what is left
 * of the block is too small, it takes a new block and leaves the rest of the
 * old one unused. Nothing is ever freed: chk reads one file and exits, and its
 * nodes, types, symbols and token texts live until then.
 */

#define BLOCK_SIZE (64 * 1024)

/*
 * The strictest alignment any object needs. C89 has no max_align_t, so this
 * union stands in for it: it is aligned for each of its members.
 */
union align {
    long l;
    double d;
    long double ld;
    void *p;
    void (*f)(void);
};

static char *next;      /* the next free byte in the current block */
static size_t left;     /* how many bytes from next to the end of the block */

/* calloc, but chk stops if memory runs out. */
static void *must_calloc(size_t size)
{
    void *p;

    p = calloc(1, size);
    if (p == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    return p;
}

/*
 * size bytes, set to zero and aligned for any object. A request bigger than a
 * quarter of a block gets a block of its own, so the current one is not cut
 * short.
 */
void *alloc(size_t size)
{
    void *p;

    size = (size + sizeof(union align) - 1) / sizeof(union align) * sizeof(union align);
    if (size == 0)
        size = sizeof(union align);
    if (size > BLOCK_SIZE / 4)
        return must_calloc(size);
    if (size > left) {
        next = must_calloc(BLOCK_SIZE);
        left = BLOCK_SIZE;
    }
    p = next;
    next += size;
    left -= size;
    return p;
}
