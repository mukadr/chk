/* What is an lvalue is decided by what a name is, not only by the shape of the expression. */
struct P { int x; } pt, *pp = &pt;
int f(void);
int (*fp)(void) = &f;                   /* a function's name has an address, though it is no lvalue */
char (*s)[4] = &"abc";                  /* a string literal is an array object */

void g(int n)
{
    int a[2], *p = a;
    int (*fq)(void) = &*fp;             /* *fp designates a function, which has an address too */

    n = 1;                              /* a parameter is a variable */
    (n) = 2;                            /* parentheses make no node */
    *p = 3;
    a[1]--;
    pp->x++;
    (*pp).x = 4;
    ++(struct P) { 1 }.x;               /* a compound literal is an object, so its member is one */
}
