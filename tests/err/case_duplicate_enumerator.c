/* expect: case value 2 is already used on line 6 */
enum Color { RED, GREEN, BLUE };
int g(int x)
{
    switch (x) {
    case BLUE:
    case 2:                         /* BLUE is 2 */
        break;
    }
    return 0;
}
