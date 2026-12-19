/* expect: arithmetic on a pointer to an incomplete type */
struct S;
struct S *f(struct S *p)
{
    return p + 1;       /* S has no size until its body */
}
struct S { int x; };
