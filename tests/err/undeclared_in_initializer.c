/* expect: 'start' undeclared */
int f(void)
{
    int list[] = { 1, 2, start };   /* inside a brace list */
    return list[0];
}
