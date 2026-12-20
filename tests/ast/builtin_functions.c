/* options: -std=gnu11 */
/* GNU C declares GCC's built-in functions, with their prototypes; one that takes any type has none, as __builtin_constant_p. */
struct S { int x; } s, t;
unsigned long long carry;
long f(long x)
{
    __builtin_memcpy(&s, &t, sizeof s);                 /* struct pointers to void *: as by assignment */
    if (__builtin_expect(x > 0, 0))
        return __builtin_bswap64(x);                    /* unsigned long, on x86_64 */
    __builtin_prefetch(&s, 1, 3);                       /* more arguments after its const void * */
    carry = __builtin_addcll(1, 2, 0, &carry);
    return __builtin_constant_p(x) + __builtin_clzl(x) + (long) __builtin_strlen("abc");
}
void g(void)
{
    __builtin_unreachable();
}
