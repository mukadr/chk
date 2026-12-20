/* A call gives a prototype as many arguments as it has parameters, each converted as if by assignment. */
struct S { int x; } s;
int takes(int *p, double d, struct S s);
int none(void);
int some(const char *fmt, ...);
int old();
int vsome(const char *fmt, __builtin_va_list ap);
void vf(void);
int (*fp)(int);
int a[3];

int f(const char *fmt, ...)
{
    __builtin_va_list ap;

    __builtin_va_start(ap, fmt);
    takes(a, 1, s);             /* an array as a pointer, an int as a double */
    takes(0, 'c', s);           /* a null pointer constant */
    none();                     /* (void) takes none */
    some("x");                  /* at least one */
    some("%d %s", 1, s, a);     /* the rest, past the parameters, aren't checked */
    old(1, 2.0, s);             /* nor are the arguments of a function declared with () */
    vsome(fmt, ap);             /* a va_list is passed on */
    fp(1.5);
    (*fp)(1);
    __builtin_va_end(ap);
    return 0;
}

int takes(int *p, double d, struct S s)
{
    return *p + d + s.x;
}
