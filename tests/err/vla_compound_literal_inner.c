/* expect: a compound literal can't have a variable length array type */
void f(int n)
{
    int (*p)[n] = (int [2][n]) { { 1 } };
    (void) p;
}
