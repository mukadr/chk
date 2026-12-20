/* expect: the initialization of 'q' drops the 'const' of what the pointer points to */
const int *cp;
void f(void)
{
    int *q = cp;
}
