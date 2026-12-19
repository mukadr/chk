/* expect: '&' can't take the address of register variable 'rs' */
struct T { int m; };
void g(void)
{
    register struct T rs;
    int *p = &rs.m;             /* a part of rs has no address either */

    (void) p;
}
