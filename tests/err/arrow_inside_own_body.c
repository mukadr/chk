/* expect: 'struct S' is incomplete here: it has no members yet */
struct S *gp;
struct S {
    int x;
    int a[sizeof gp->x];    /* S is complete only at its }, though x is above */
};
