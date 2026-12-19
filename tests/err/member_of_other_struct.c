/* expect: 'x' is not a member of 'struct A' */
struct A { int a; };
struct B { int x; };
int f(struct A *p)
{
    return p->x;        /* members are looked for in the struct the left operand has */
}
