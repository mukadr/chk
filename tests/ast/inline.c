/* C99: inline, a function specifier, read among the specifiers like a storage class. */
inline int twice(int x);
static inline int square(int x)
{
    return x * x;
}
int inline static cube(int x);          /* in any position */
extern inline inline long f(void);      /* it may repeat */
void (*fp)(inline int);                 /* on a parameter too: that it makes no sense is semantic */

int main(void)
{
    inline int local(void);             /* in a block */
    return square(2);
}
