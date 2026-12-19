/* expect: case value -3 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case -7 / 2:                /* toward zero */
    case -3:
        break;
    }
    return 0;
}
