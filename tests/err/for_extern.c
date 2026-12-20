/* expect: 'i' can't be declared 'extern' in a for header: only auto or register */
void f(void)
{
    for (extern int i; ;)
        break;
}
