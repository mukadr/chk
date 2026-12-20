/* expect: a compound literal can't have a variable length array type */
void f(int n)
{
    int *p = (int [n]) { 1 };
    (void) p;
}
