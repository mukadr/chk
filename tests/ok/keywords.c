/*
 * Every keyword, each where it means itself. The scanner finds keywords by a
 * binary search, so if keywords[] were out of order, some of them would be read
 * as names, and this file would be rejected.
 */
typedef struct S { int a; } S;
union U { long l; };
enum E { A };
extern void (*hook)(void);
static inline int f(register int x, ...)
{
    auto _Bool b = 1;
    const volatile unsigned short u = 0;
    signed char c = 'c';
    char *restrict p = 0;
    float fl = 1.0f;
    double _Complex z;
    __builtin_va_list ap;
    unsigned long o = __builtin_offsetof(struct S, a);

    __extension__ (void)sizeof(z);
    if (x)
        goto out;
    else
        x = __builtin_va_arg(ap, int);
    for (;;)
        break;
    while (b)
        continue;
    do
        x--;
    while (0);
    switch (x) {
    case 0:
        return c + fl + u + o;
    default:
        break;
    }
out:
    return p == 0;
}
/* prefixes and extensions of keywords are names: the search must not stop early */
int in, int_, forward, d, dox, _Boo, _Boolean, whiles, s, structs, __extension;
