/* expect: case value 0 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case 0 && 1 / 0:            /* the division is never evaluated */
    case 0:
        break;
    }
    return 0;
}
