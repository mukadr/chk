/* expect: case value 65 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case '\101':                /* three octal digits at most */
    case 65:
        break;
    }
    return 0;
}
