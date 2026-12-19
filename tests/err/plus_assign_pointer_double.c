/* expect: '+=' needs numbers, or a pointer and an integer */
void f(int *p)
{
    p += 1.0;
}
