/* expect: 'A' is declared in a for header, which may declare only objects */
void f(void)
{
    for (enum { A } e = A; ;)           /* no tag, but an enumerator */
        break;
}
