/* expect: '+' needs arithmetic operands */
struct S { int x; };
void f(struct S s)
{
    s + 1;              /* neither a number nor a pointer */
}
