/* expect: unary '+' needs an arithmetic operand */
struct S { int x; };
void f(struct S s)
{
    +s;
}
