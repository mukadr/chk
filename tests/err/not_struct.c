/* expect: '!' needs a scalar operand: a number or a pointer */
struct S { int x; };
int f(struct S s)
{
    return !s;
}
