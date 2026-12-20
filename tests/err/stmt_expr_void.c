/* options: -std=gnu11 */
/* expect: the initialization of 'x' uses the value of a void expression, which has none */
/* With no expression statement last, a statement expression is void, and has no value. */
int f(void)
{
    int x = ({ if (1) ; });
    return x;
}
