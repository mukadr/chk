/* expect: case value 97 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case 'a':
    case 97:
        break;
    }
    return 0;
}
