/* expect: '<=' needs real numbers or two pointers */
int f(double _Complex z)
{
    return z <= 1.0;    /* complex numbers have no order */
}
