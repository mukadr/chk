/* options: --target=x86_64-linux */
/* A va_list is an array on x86-64, so a parameter of the type is a pointer, which a null pointer constant may be. */
void f(int n, __builtin_va_list ap);
void g(void)
{
    f(1, 0);
    f(2, (void *) 0);
}
