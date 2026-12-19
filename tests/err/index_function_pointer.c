/* expect: arithmetic on a pointer to a function */
void f(int (*fp)(void))
{
    fp[0];
}
