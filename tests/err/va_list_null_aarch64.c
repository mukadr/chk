/* options: --target=aarch64-linux */
/* expect: argument 2 of 'f' mixes types */
/* A va_list is a struct on aarch64, which no null pointer is. */
void f(int n, __builtin_va_list ap);
void g(void)
{
    f(1, 0);
}
