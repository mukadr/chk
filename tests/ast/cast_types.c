/* A cast has the type it names, as a value: without its qualifiers. */
struct S;
struct T { int x; } t;
int i, *p, a[3];
double d;
double _Complex z;
int f(void);
void v(void);

void g(void)
{
    (long) p;                   /* a pointer to an integer */
    (int *) i;                  /* and back */
    (char *) a;                 /* an array is converted to a pointer first */
    (long) f;                   /* and so is a function */
    (struct S *) p;             /* a pointer to an incomplete struct is a scalar like any other */
    (_Bool) p;
    (double) z;                 /* a complex number to a real one */
    (unsigned char) d;
    (const int) i;              /* the qualifier is gone: a cast gives a value, which has none */
    (void) t;                   /* anything can be thrown away, a struct too */
    (void) v();                 /* and so can void */
}
