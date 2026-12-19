/* expect: 'n' is declared twice in one scope: the first is on line 4 */
int f(void)
{
    int n = 1;
    int n = 2;
    return n;
}
