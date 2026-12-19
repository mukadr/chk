/* expect: 'x' is declared again with another type: the first is on line 2 */
int x;

void f(void)
{
    int x;                      /* no linkage: it hides the file's x */
    {
        extern long x;          /* external, so the file's x all the same */
    }
}
