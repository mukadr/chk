/* expect: the call returns incomplete type 'struct S' */
struct S;
struct S g(void);       /* declaring it is fine */
void f(void)
{
    g();                /* calling it is not: the call makes a struct S */
}
struct S { int x; };
