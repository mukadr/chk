/* C99: inline, a function specifier, read among the specifiers like a storage class. */
inline int twice(int x);
static inline int square(int x)
{
    return x * x;
}
int inline static cube(int x);          /* in any position */
extern inline inline long f(void);      /* it may repeat */

int main(void)
{
    inline int local(void);             /* in a block */
    return square(2);
}

int twice(int x)                        /* an inline function of external linkage is defined in the file */
{
    return 2 * x;
}
long f(void)
{
    return 0;
}
