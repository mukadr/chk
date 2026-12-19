/* expect: 'y' is declared again with another type: the first is on line 4 */
void f(void)
{
    extern int y;               /* no y in scope: external */
}

long y;                         /* the same y, though neither sees the other */
