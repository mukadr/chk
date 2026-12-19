/* expect: 'x' is declared again with another type: the first is on line 6 */
int x;

void f(void)
{
    extern int x;
    {
        extern long x;          /* the nearest x further out, the block's extern */
    }
}
