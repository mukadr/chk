/* A label is a name and a ':' before a statement, which it holds like case does. */
int main(void)
{
    int x;

    x = 0;                  /* a name followed by anything but ':' is still an expression */
again:
    x = x + 1;
    if (x < 10)
        goto again;
    {
    first:                  /* a label may be the first statement of a block */
        x = x ? 1 : 2;      /* the ':' of a conditional comes after an operand, not a name */
    }
    switch (x) {
    case 1:
    inside:                 /* labels mix with case labels */
        break;
    }
x:                          /* labels have their own name space: x is also a variable */
a: b:                       /* stacked labels nest, like stacked case labels */
    goto out;
out:
    ;                       /* a label needs a statement, so this one gets an empty one */
    return x;
}
