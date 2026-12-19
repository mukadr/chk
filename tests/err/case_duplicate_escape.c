/* expect: case value 10 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case '\n':
    case 10:
        break;
    }
    return 0;
}
