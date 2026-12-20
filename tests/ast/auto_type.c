/* options: -std=gnu11 */
/* GNU C's __auto_type x = e declares x with the type of e's value: an array or a function converts and the value's qualifiers go, while those written stay. The name is declared after e. */
int g;
const int c = 1;
int a[3];
__auto_type x = 1;
static __auto_type y = 2UL;
void f(void)
{
    __auto_type d = c;                  /* int: the value has no qualifiers */
    const __auto_type e = g;            /* const int: qualifiers written stay */
    __auto_type p = a;                  /* int *: the array converts */
    __auto_type fp = f;                 /* void (*)(void) */
    __auto_type x = x + 1L;             /* long: the x in it is the one at file scope */
    __auto_type q __attribute__((unused)) = &e;
    __auto_type l = ({ again: 1; });    /* its initializer checked once: the label is defined once */
    for (__auto_type i = 0; i < 3; i++)
        d += i;
    p++;
}
