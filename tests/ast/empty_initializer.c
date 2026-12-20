/* options: -std=gnu11 */
/* GNU C's empty brace list fills an object with zeros, as C23's does: a scalar, an aggregate, a compound literal, even a variable length array. An array of unknown size gets no element. */
struct S { int a, b; };
struct S s = {};                        /* all zeros */
int x = {};                             /* a scalar too */
char buf[8] = {};
int none[] = {};                        /* an array of no elements */
struct S t[2] = { {}, { 1 } };          /* inside a list */
void f(int n)
{
    struct S *p = &(struct S) {};       /* a compound literal */
    int v[n] = {};                      /* a variable length array may take it: it only zeros */
    (void) p; (void) v;
}
