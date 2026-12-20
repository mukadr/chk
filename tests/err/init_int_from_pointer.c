/* expect: the initialization of 'i' makes an integer from a pointer */
int *p;
void f(void)
{
    int i = p;
}
