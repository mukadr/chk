/* The usual arithmetic conversions where long has 64 bits. */
/* options: --target=x86_64-linux */
void f(char c, short s, unsigned short us, _Bool b, int i, unsigned u, long l, unsigned long ul,
    long long ll, unsigned long long ull, float x, double d, long double ld, float _Complex fc, double _Complex dc)
{
    c + c;                      /* both promoted: int */
    us * s;                     /* int */
    b ^ b;                      /* int */
    u + i;                      /* the same rank: unsigned wins */
    i - l;                      /* the higher rank wins */
    u + l;                      /* long if it holds every unsigned int, unsigned long if not */
    ul + ll;                    /* long long if it holds every unsigned long, unsigned long long if not */
    l * ull;                    /* unsigned of the higher rank */
    u % i;
    u & l;                      /* the bitwise ones convert too */
    i | ll;
    i / x;                      /* any floating operand: floating */
    x * d;                      /* the wider */
    d + ld;
    fc + d;                     /* a complex one makes it complex: double _Complex */
    i - dc;
    l << i;                     /* a shift has its left operand's type, promoted */
    i << l;                     /* however wide the right one is */
    c >> 1;
}
