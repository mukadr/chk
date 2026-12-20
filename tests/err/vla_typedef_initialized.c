/* expect: 'a' is a variable length array, which can't be initialized */
void f(int n)
{
    typedef int T[n];
    T a = { 1 };
}
