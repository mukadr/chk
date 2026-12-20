/* options: -std=gnu11 */
/* In GNU C, a function returning void may return an expression of type void, as the kernel's memcpy_flushcache returns __memcpy_flushcache(...). */
void g(void);
const void cv(void);
void f(int x)
{
    if (x)
        return g();
    if (x > 1)
        return (void) x;
    return cv();                /* a qualified void too */
}
