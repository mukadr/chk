/* Parentheses in a declarator group a star with the name, so the suffixes after them apply first. */
int (*p)[3];            /* a pointer to an array of 3 ints */
int *q[3];              /* without them: an array of 3 pointers */
int (*(*pp))[3];        /* a pointer to a pointer to an array */
int (*m[2])[3];         /* an array of 2 pointers to arrays of 3 ints */
int *(*r)[4];           /* a pointer to an array of 4 pointers */
int (x);                /* parentheses around the name alone change nothing */
int ((y))[2], (*z);     /* nor do extra ones; each declarator has its own */
typedef char (*Line)[80];
Line l;

void f(void)
{
    long (*a)[2], b;
}
