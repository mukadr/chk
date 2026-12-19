/* expect: '/' needs arithmetic operands */
struct S { int x; };
void f(struct S s)
{
    s / 2;
}
