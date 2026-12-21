/* options: -std=gnu11 */
/* expect: the initialization of 'g' is not a constant, which an object of static storage duration needs */
/* The cast is a constant only of a constant. */
union U { long l; int *p; };
int *ip;
union U g = (union U)ip;
