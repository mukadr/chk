/* expect: 'T' is declared in a for header, which may declare only objects */
void f(void)
{
    for (typedef int T; ;)
        break;
}
