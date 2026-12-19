/* expect: '--' needs a real number or a pointer */
struct S { int x; };
void f(struct S s)
{
    --s;
}
