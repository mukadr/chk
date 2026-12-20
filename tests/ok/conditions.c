/* A condition is a scalar, a number or a pointer, compared with 0. */
struct S { int x; } s;
int a[3];

void f(int *p, double d, void (*fp)(void))
{
    if (p)
        ;
    while (d)
        ;
    do
        ;
    while (a);                  /* an array is a pointer, never null */
    for (; fp; )
        ;
    for (;;)                    /* no condition is as good as 1 */
        break;
    if (s.x)
        ;
}
