/* expect: the return makes a pointer from an integer that is no null pointer constant */
int *f(void)
{
    return 1;
}
