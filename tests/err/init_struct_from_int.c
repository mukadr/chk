/* expect: the initialization of 'u' mixes types that don't convert to each other */
struct S { int x; };
void f(void)
{
    struct S u = 1;
}
