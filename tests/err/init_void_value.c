/* expect: the initialization of 'i' uses the value of a void expression, which has none */
void g(void);
void f(void)
{
    int i = g();
}
