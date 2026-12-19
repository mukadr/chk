/* expect: case value 1 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case -1 < 0:                /* both int: compared as signed */
    case 1:
        break;
    }
    return 0;
}
