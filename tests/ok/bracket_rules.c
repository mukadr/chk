/* static and qualifiers in brackets go on a parameter's outermost array; [*] on a parameter of a function that isn't defined. */
void a(int m[static 2][3]);
void b(int m[const 2][3]);
void c(int n, int x[*]);
void d(int x[*][*]);                    /* [*] at any level */
void e(int (*p)[*]);
void f(int n, int x[n])                 /* a definition gives its sizes */
{
}
void g(int (*fp)(int x[*]))             /* fp's parameters are a declaration's, not g's */
{
}
void h(int x[static 3])
{
}
