#ifndef SEMA_H
#define SEMA_H

struct node;
struct target;

/*
 * The semantic phase: check the tree of a whole file, as parse made it, for
 * what the grammar allows but C doesn't, for the given target, whose sizes
 * decide some types. Reports the first error and exits.
 */
void check(struct node *unit, const struct target *target);

#endif
