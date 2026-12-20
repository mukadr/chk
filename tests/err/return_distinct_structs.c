/* expect: the return mixes types that don't convert to each other */
struct S { int x; };
struct T { int x; } t;
struct S f(void)
{
    return t;
}
