/* expect: expected ';', found 'y' */
/* the variable T hides the typedef, so T y is not a declaration */
typedef int T;

void f(void)
{
    int T;
    T y;
}
