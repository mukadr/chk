/* expect: 'x' is declared twice in one scope: the first is on line 4 */
int f(void)
{
    int x = 0;
    extern int x;   /* the first x has no linkage, so the two can't mean one object */
    return x;
}
