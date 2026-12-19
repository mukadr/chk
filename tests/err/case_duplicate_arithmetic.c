/* expect: case value 6 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case 2 * 3:
    case 1 + 5:
        break;
    }
    return 0;
}
