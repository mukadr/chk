/* A function's types must be complete at its body, and only there. */
struct S f(struct S s);         /* a prototype: S has no body yet, and needs none */
void g(struct S *p)             /* a pointer is complete */
{
}

struct S { int x; };

struct S f(struct S s)          /* complete at the body */
{
    return s;
}
