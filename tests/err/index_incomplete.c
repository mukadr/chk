/* expect: arithmetic on a pointer to an incomplete type */
struct S;
void f(struct S *p)
{
    p[1];               /* S has no size until its body */
}
struct S { int x; };
