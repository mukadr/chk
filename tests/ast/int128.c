/* options: -std=gnu11 --target=x86_64-linux */
/* GNU C's __int128, of rank above long long, on a target whose long is 8 bytes. Its constants' values wait, as chk computes in 64 bits. */
typedef unsigned __int128 u128;
typedef __int128 s128;
signed __int128 si;
u128 big = (u128) 1 << 100;             /* a constant wider than 64 bits: its value waits */
unsigned long long low;
int sizes[sizeof (s128)];
_Static_assert((u128) 1 << 64 != 0, "128 bits");  /* waits: in 64 bits, it would fail */
void f(void)
{
    u128 a = big * low;                 /* unsigned long long converts to unsigned __int128 */
    __int128 b = si + 1;                /* int converts to __int128 */
    __int128 c = low + si;              /* the higher rank wins: __int128 */
    unsigned long long d = (unsigned long long) (a >> 64);
    _Static_assert((u128) -1 > 0, "unsigned");
    (void) (si + big);                  /* one rank, so the unsigned type wins */
    (void) (big + si);                  /* in either order */
    (void) b; (void) c; (void) d;
}
