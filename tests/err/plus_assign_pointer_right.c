/* expect: '+=' needs numbers, or a pointer and an integer */
void f(int i, int *p)
{
    i += p;             /* i + p is a pointer, which i can't hold */
}
