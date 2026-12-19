/* expect: case value 2 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case 0 ? 1 : 2:
    case 2:
        break;
    }
    return 0;
}
