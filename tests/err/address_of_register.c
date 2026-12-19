/* expect: '&' can't take the address of register variable 'r' */
void g(void)
{
    register int r = 0;
    int *p = &r;                /* r may live in a register, which has no address */

    (void) p;
}
