/* expect: the initialization of a compound literal drops the 'const' of what the pointer points to */
const int ci;
int *f(void)
{
    return *(int *[]) { &ci };
}
