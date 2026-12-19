/* expect: case value 0 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case -1 < 0u:               /* -1 becomes 4294967295 first */
    case 0:
        break;
    }
    return 0;
}
