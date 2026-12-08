/* case and default are labels: each one holds the statement after it. */
int main(void)
{
    int x;
    int n;

    switch (x) {
    case 0:
        n = 1;
        break;              /* not under the label: the next statement of the block */
    case 1:
    case 2:                 /* stacked labels: a case inside a case */
        n = 2;
        break;
    case 1 + 2 * 3:         /* the value is an expression, kept as written */
    case x ? 8 : 9:         /* a conditional is the widest a case value can be */
        n = 3;
    default:
        n = 4;
    }
    switch (x)
        default:            /* a label needs no block around it */
            ;
    switch (x) {
        n = 0;              /* a label need not come first */
    default:
    case 'a':               /* nor does default come last */
        ;
    }

    return n;
}
