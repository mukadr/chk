/* expect: case value -1 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case -7 % 2:                /* the sign of the dividend */
    case -1:
        break;
    }
    return 0;
}
