/* expect: the first operand of va_arg must be a va_list */
int g(int n, ...)
{
    return __builtin_va_arg(n, int);
}
