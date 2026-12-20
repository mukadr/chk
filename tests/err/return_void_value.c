/* expect: the return uses the value of a void expression, which has none */
void g(void);
int f(void)
{
    return g();
}
