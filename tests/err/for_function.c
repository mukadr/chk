/* expect: 'g' is declared in a for header, which may declare only objects */
void f(void)
{
    for (int g(void); ;)
        break;
}
