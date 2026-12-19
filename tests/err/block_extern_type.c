/* expect: 'x' is declared again with another type: the first is on line 2 */
int x;

void f(void)
{
    extern long x;              /* the file's x: the types must agree */
}
