/* expect: the condition of 'do' must be a scalar: a number or a pointer */
struct S { int x; } s;
void f(void)
{
    do
        ;
    while (s);
}
