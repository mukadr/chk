/* expect: the condition of 'if' must be a scalar: a number or a pointer */
struct S { int x; } s;
void f(void)
{
    if (s)
        ;
}
