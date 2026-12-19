/* A body written in a type name or a parameter is shown, and checked, as part of the node whose type it is. */
enum { N = 4 };

void proto(struct P { int a[N]; } *p);          /* a parameter of a declaration */

int f(struct D { int d; } *p, int n, ...)      /* a parameter of a definition */
{
    __builtin_va_list ap;
    int size;
    struct L *l;

    size = sizeof (struct S { int s[N]; });     /* sizeof */
    size = sizeof (enum { E = N }) + E;         /* E is declared around the sizeof, not in it */
    size = (int) (struct C { int c; } *) 0;     /* a cast */
    l = &(struct L { int x; }) { 1 };           /* a compound literal: the L declared above */
    size = __builtin_va_arg(ap, struct V { int v; } *)->v;   /* va_arg */
    size = __builtin_offsetof(struct O { int a, b; }, b);    /* offsetof */
    size = sizeof (struct A { int a; } (*)(struct B { int b; }));    /* B's body is its parameter's */
    return size + p->d + l->x + n;
}
