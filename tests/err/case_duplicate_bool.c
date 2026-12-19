/* expect: case value 1 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case (_Bool) 5:             /* anything but 0 is 1 */
    case 1:
        break;
    }
    return 0;
}
