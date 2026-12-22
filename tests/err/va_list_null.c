/* options: --target=x86_64-linux */
/* expect: the initialization of 'ap' mixes types */
/* expect: argument 2 of 'f' mixes types */
/* expect: argument 2 of 'f' mixes types */
/* On x86-64 only a parameter makes a va_list, an array, a pointer; and no other number is a null one. */
void f(int n, __builtin_va_list ap);
void g(int zero)
{
    __builtin_va_list ap = 0;

    f(1, 1);
    f(2, zero);
}
