/* options: -std=gnu11 */
/* GNU C's typeof of an expression is the expression's type, which the semantic phase fills in: an array or a function keeps its type, as no conversion is made, and the expression is not evaluated. */
const int c = 1;
int arr[4];
typeof(c) a = 2;                        /* keeps const */
__typeof_unqual__(c) b;                 /* drops it */
typeof(arr) d;                          /* an array, not a pointer */
typeof("ab") e;
typeof(c + 1L) f;                       /* the usual arithmetic conversions */
typedef typeof(&arr[0]) P;
const P g = 0;                          /* const on the pointer, through the typedef */
int fn(int x);
extern typeof(fn) fn;                   /* declares a function, as the kernel's EXPORT_SYMBOL does */
void k(typeof(c) x)
{
    int i = 0;
    typeof(i++) j = i;                  /* i++ is not evaluated */
    __typeof__(k) *fp = k;
    j = (typeof(c + 1L)) i;             /* in a type name, a cast's */
}
