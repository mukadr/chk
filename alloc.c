#include <stdio.h>
#include <stdlib.h>
#include "alloc.h"

/*
 * Memory, in two kinds.
 *
 * alloc is a bump allocator, for what lives until chk exits. It takes memory
 * from the system a block at a time, and hands it out by moving a pointer
 * forward through the block. When what is left of the block is too small, it
 * takes a new block and leaves the rest of the old one unused. Nothing is ever
 * freed: chk reads one file and exits, and its nodes, types, symbols and token
 * texts live until then.
 *
 * grow is for a list that grows and is freed when it is done with, with
 * may_be_full to tell when it needs to.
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

/* realloc, but chk stops if memory runs out. */
void *grow(void *p, size_t size)
{
    p = realloc(p, size);
    if (p == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    return p;
}

/*
 * Might a list of n items be full, so that one more needs a bigger one? A list
 * doubles when it might be, rather than growing by one item at a time, so a
 * list of n items is moved at most about log2(n) times:
 *
 *     if (may_be_full(n))
 *         list = grow(list, (n > 0 ? 2 * n : 1) * sizeof(*list));
 *     list[n++] = item;
 *
 * The room is never written down. A list that starts empty, as NULL and 0, and
 * grows only this way always has room for at least the smallest power of two
 * that is n or more, so it can only be full when n is 0 or a power of two.
 * Making n smaller, as #endif does to pp->ifs, keeps that true.
 */
int may_be_full(size_t n)
{
    return (n & (n - 1)) == 0;  /* true for 0 too */
}
