/* expect: va_arg can't read a function */
void g(int n, ...)
{
    __builtin_va_list ap;

    __builtin_va_start(ap, n);
    (void) __builtin_va_arg(ap, int (void));
}
