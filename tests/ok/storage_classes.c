/* Each storage class where C allows it: register on a parameter, extern with no initializer and functions with extern or none in a block. */
static int count = 1;
extern int count;                       /* the same count, still internal */
extern int total;
extern int defined = 1;                 /* at file scope, extern may have an initializer: a definition */
int f(register int n, register char *); /* register on a parameter, named or not */

static int f2(void)
{
    return 0;
}

int f(register int n, register char *p)
{
    auto int a = n;
    register int r = a;
    static int s;
    extern int total;                   /* declared, defined elsewhere */
    extern int g(void);
    int h(void);                        /* extern, with no storage class written */

    (void) p;
    return r + s + total + g() + h() + f2();
}
