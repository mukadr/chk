/* GCC's <stdarg.h> makes va_start, va_end and va_copy into these, which no header declares. */
void f(int n, ...)
{
    __builtin_va_list ap, copy;

    __builtin_va_start(ap, n);
    __builtin_va_copy(copy, ap);
    __builtin_va_end(copy);
    __builtin_va_end(ap);
}
