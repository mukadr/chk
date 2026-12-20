/* expect: the condition of 'for' must be a scalar: a number or a pointer */
union U { int x; } u;
void f(void)
{
    for (; u; )
        ;
}
