/* expect: sizeof can't be applied to an incomplete type */
extern int a[];
unsigned long n = sizeof a;     /* its size is in another file */
