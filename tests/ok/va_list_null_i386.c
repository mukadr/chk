/* options: --target=i386-linux */
/* A va_list is a char * on i386: a null pointer constant may be stored in one too. */
void f(int n, __builtin_va_list ap);
void g(void)
{
    __builtin_va_list ap = 0;

    ap = (void *) 0;
    f(1, 0);
}
