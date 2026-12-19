#ifndef SEMA_H
#define SEMA_H

struct node;

/*
 * The semantic phase: check the tree of a whole file, as parse made it, for
 * what the grammar allows but C doesn't. Reports the first error and exits.
 */
void check(struct node *unit);

#endif
