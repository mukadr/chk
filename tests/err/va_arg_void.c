/* expect: va_arg can't read an incomplete type */
void g(int n, ...)
{
    __builtin_va_list ap;

    __builtin_va_start(ap, n);
    __builtin_va_arg(ap, void);
}
