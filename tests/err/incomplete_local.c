/* expect: 's' has incomplete type 'struct S' */
void f(void)
{
    struct S s;                 /* in a block, a definition: its size is needed here */
}

struct S { int x; };
