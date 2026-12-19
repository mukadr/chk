/* Each switch may have one default: a switch inside another has its own. */
int f(int a, int b)
{
    switch (a) {
    default:                /* the outer switch's default */
        switch (b) {
        default:            /* the inner one's: not a second one of the outer switch */
            return 1;
        }
    }
    switch (b) {
    default:                /* a later switch starts again */
        break;
    }
    return 0;
}
