/* expect: 's' is declared again with another type: the first is on line 2 */
static int s;

void f(void)
{
    extern char s;              /* internal or external, it is the same object */
}
