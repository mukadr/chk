/* expect: 's' has incomplete type 'struct S' */
void f(void)
{
    static struct S s;
}

struct S { int x; };
