/* __builtin_va_arg(ap, T), which <stdarg.h> makes va_arg(ap, T) into, takes a type. */
typedef __builtin_va_list va_list;
int sum(int n, ...)
{
    va_list ap;
    int total = __builtin_va_arg(ap, int);
    double d = __builtin_va_arg(ap, double) * 2;    /* a primary expression: the * comes after */
    const char *s = __builtin_va_arg(ap, const char *);
    int a[sizeof __builtin_va_arg(ap, long)];       /* the dump prints it back in an array size */
    return total;
}
