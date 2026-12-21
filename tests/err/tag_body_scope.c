/* expect: 'struct S' is incomplete here: it has no members yet */
/* The outer definition cannot complete a new tag in this block. */
struct S { int x; };
int f(void)
{
    struct S;
    struct S *p;
    return p->x;
}
