/* expect: 'g' is declared again with another type: the first is on line 4 */
void f(void)
{
    int g(int);
}

void h(void)
{
    int g(long);
}
