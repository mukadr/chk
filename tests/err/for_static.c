/* expect: 'i' can't be declared 'static' in a for header: only auto or register */
void f(void)
{
    for (static int i = 0; ;)
        break;
}
