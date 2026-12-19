/* Labels have function scope and a namespace of their own. */
int done;

int f(int n)
{
    int again = 0;          /* a variable may share a label's name: its namespace is apart */

again:
    if (n > 10) {
        n--;
        goto again;
    }
    {
        int out;
    out:                    /* an inner block's label is still the function's */
        out = n;
        return out;
    }
}

int g(int n)
{
again:                      /* each function has labels of its own */
    if (n-- > 0)
        goto again;
done:                       /* a label may share a global's name too */
    return n;
}
