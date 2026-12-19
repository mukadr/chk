/* expect: 'i' undeclared */
int f(void)
{
    for (int i = 0; i < 3; i++)
        ;
    return i;       /* the for header's scope ends with the loop */
}
