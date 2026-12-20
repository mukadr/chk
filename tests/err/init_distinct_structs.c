/* expect: the initialization of 'u' mixes types that don't convert to each other */
struct S { int x; };
struct T { int x; } t;
void f(void)
{
    struct S u = t;
}
