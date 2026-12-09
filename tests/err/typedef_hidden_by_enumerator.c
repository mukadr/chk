/* expect: expected ';', found 'x' */
/* the enumerator T hides the typedef, so T x is not a declaration */
typedef int T;

void f(void)
{
    enum { T };

    T x;
}
