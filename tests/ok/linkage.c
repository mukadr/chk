/* A name keeps one linkage: extern, and a function with no storage class, take the one before them. */
static int counter;
extern int counter;             /* still internal: extern takes static's linkage */

static int helper(void);
int helper(void);               /* a function with no storage class does too */
int helper(void)
{
    return counter;
}

int shared;
extern int shared;              /* external both times */

extern int later(void);
int later(void)
{
    return 0;
}

void f(void)
{
    extern int outside;
    extern int outside;         /* in a block, two externs agree */
}
