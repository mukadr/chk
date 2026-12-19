/* expect: case value 44 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case (unsigned char) 300:   /* 300 - 256 */
    case 44:
        break;
    }
    return 0;
}
