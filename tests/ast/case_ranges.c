/* options: -std=gnu11 */
/* GNU C's case range is each value from its low end to its high end, both converted to the switch's type: none may be another case's. One whose low end is above its high end has none: with an unsigned switch, -1 ... 0 is such a range. */
int f(int i, unsigned u)
{
    switch (i) {
    case -5 ... -1:
        return 1;
    case 0:
    case 'a' ... 'z':
    case 1 ... 3:
        return 2;
    case 5 ... 1:                       /* empty, so it overlaps neither 1 ... 3 nor 4 */
    case 4:
        return 3;
    }
    switch (u) {
    case -1 ... 0:                      /* empty in unsigned */
    case 0:
        return 4;
    case 1 ... 0x100000005:             /* the high end converted: 1 ... 5 */
    case 7:
        return 5;
    }
    switch (i) {
    case 9 ... 6:                       /* empty, so 0 ... 20 doesn't overlap it */
    case 0 ... 20:
        return 6;
    }
    return 0;
}
