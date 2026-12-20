/* expect: 'c' is a variable length array, which can't be initialized */
void f(int n)
{
    char c[n] = "ab";
}
