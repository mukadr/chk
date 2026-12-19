/* expect: case value -4 is already used on line 5 */
int g(long long x)
{
    switch (x) {
    case -8LL >> 1:             /* in all 64 bits the sign comes in */
    case -4:
        break;
    }
    return 0;
}
