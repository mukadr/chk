/* expect: a second 'default' in one switch: the first is on line 6 */
int f(int a)
{
    switch (a) {
    case 1:
    default:
        if (a > 2) {
    default:            /* deeper inside, but in the same switch */
            return 1;
        }
    }
    return 0;
}
