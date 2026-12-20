/* An inline definition of external linkage has no modifiable static object and names nothing of internal linkage; any other function may. */
static int hidden;
static int helper(void)
{
    return 0;
}
enum { LIMIT = 3 };

inline int a(void)                      /* an inline definition: what it holds is const, or has no linkage */
{
    static const int n = 1;
    static const int table[2] = { 1, 2 };   /* an array of const ints is no modifiable object */
    static int *const p = 0;
    extern int shared;                  /* external linkage */
    int local = LIMIT;                  /* an enumerator has no linkage */

    return n + table[0] + local + shared + (p == 0);
}

static inline int b(void)               /* internal linkage: anything goes */
{
    static int count;

    return count++ + hidden + helper();
}

extern inline int c(void)               /* extern makes it an external definition */
{
    static int count;

    return count++ + hidden;
}

inline int d(void)
{
    static int count;

    return count++ + helper();
}
int d(void);                            /* a declaration with no inline, even after: an external definition */
