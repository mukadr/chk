/* expect: sizeof can't be applied to an incomplete type */
extern int a[];
unsigned long n = sizeof a;     /* a has no size yet */
int a[3];
