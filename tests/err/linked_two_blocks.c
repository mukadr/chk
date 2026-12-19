/* expect: 'y' is declared again with another type: the first is on line 4 */
void f(void)
{
    extern int y;
}

void g(void)
{
    extern long y;
}
