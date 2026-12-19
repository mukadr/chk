/* What can be stored into: an lvalue that is no array, not const, and holds nothing const. */
struct C { const int k; int m; } c;
struct W { struct C in; } w;
struct D { const int *p; int m; } d1, d2;   /* what p points to is const, not p */
struct S { int a[2]; } s1, s2;
const int *cp;

void g(void)
{
    cp = 0;                     /* a pointer to const can point elsewhere */
    c.m = 1;                    /* a member that isn't const, of a struct that has one */
    w.in.m++;
    d1 = d2;
    s1 = s2;                    /* an array is assigned as part of a struct */
    "abc"[0] = 'x';             /* a char [4], not const: undefined when run, but no constraint forbids it */
}
