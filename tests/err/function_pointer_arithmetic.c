/* expect: arithmetic on a pointer to a function */
void f(int (*fp)(void))
{
    fp + 1;             /* a function is no object, and has no size */
}
