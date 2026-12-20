/* expect: the condition of 'while' must be a scalar: a number or a pointer */
void g(void);
void f(void)
{
    while (g())
        ;
}
