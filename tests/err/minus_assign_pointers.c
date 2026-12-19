/* expect: '-=' needs numbers, or a pointer and an integer */
void f(int *p, int *q)
{
    p -= q;             /* p - q is a distance, not a pointer */
}
