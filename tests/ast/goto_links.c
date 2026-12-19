/* Each goto is linked to its own function's label: two functions may use one name. */
int f(int n)
{
    goto again;             /* forward, to the label below */
again:
    if (n-- > 0)
        goto again;         /* back, to the same one */
    return n;
}

int g(int n)
{
again:
    if (n-- > 0)
        goto again;         /* g's again, not f's */
    return n;
}

int h(void)
{
    return 0;               /* no labels: f's and g's gotos are linked already */
}
