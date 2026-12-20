/* expect: the initialization of 'q' makes a pointer from an integer that is no null pointer constant */
void f(void)
{
    int *q = 1;
}
