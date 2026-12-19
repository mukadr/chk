/* expect: 'struct S' is incomplete here: it has no members yet */
struct S;
int f(struct S *p)
{
    return p->x;        /* S has no members until its body */
}
struct S { int x; };
