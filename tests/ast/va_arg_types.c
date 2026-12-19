/* options: --target=x86_64-linux */
/* va_arg gives a value of the type asked for; offsetof gives a size_t. */
struct T { int x; char c; };

unsigned long g(int n, ...)
{
    __builtin_va_list ap, *pp = &ap;
    int i;
    struct T t;

    __builtin_va_start(ap, n);
    i = __builtin_va_arg(ap, const int);        /* the const is gone: a value has none */
    t = __builtin_va_arg(*pp, struct T);        /* any va_list will do, through a pointer too */
    __builtin_va_end(ap);
    return __builtin_offsetof(struct T, c) + i + t.x;
}
