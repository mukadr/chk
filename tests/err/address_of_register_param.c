/* expect: '&' can't take the address of register variable 'n' */
int *g(register int n)
{
    return &n;
}
