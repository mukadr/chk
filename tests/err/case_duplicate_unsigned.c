/* expect: case value 4294967295 is already used on line 5 */
int g(unsigned x)
{
    switch (x) {
    case -1:                    /* converted to unsigned: 4294967295 */
    case 0xffffffff:
        break;
    }
    return 0;
}
