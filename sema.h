#ifndef SEMA_H
#define SEMA_H

struct node;
struct options;
struct target;
struct token;

/* The same character value in #if and in a C expression. */
unsigned long long character_value(const struct target *target, struct token t);

/*
 * The semantic phase: check the tree of a whole file, as parse made it, for
 * what the grammar allows but C doesn't, with the options it was read with:
 * the target, whose sizes decide some types, and whether it is GNU C, which
 * relaxes some rules. After an error it goes on, to report the others: see
 * error_count().
 */
void check(struct node *unit, const struct options *options);

#endif
