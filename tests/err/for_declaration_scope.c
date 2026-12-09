/* expect: expected ';', found 'x' */
/* the header's T, a variable, hides the type T in the body: T x is not a declaration there */
typedef int T;

void f(void)
{
    for (T T = 0; T < 3; T++)
        T x;
}
