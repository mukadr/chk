/* expect: the return drops the 'const' of what the pointer points to */
int *f(const int *p)
{
    return p;
}
