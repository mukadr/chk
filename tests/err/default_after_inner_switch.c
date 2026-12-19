/* expect: a second 'default' in one switch: the first is on line 6 */
int f(int a, int b)
{
    switch (a) {
    case 1:
    default:
        switch (b) {
        default:        /* the inner switch's own */
            break;
        }
    default:            /* the outer switch's again, once the inner one ends */
        return 0;
    }
    return 1;
}
