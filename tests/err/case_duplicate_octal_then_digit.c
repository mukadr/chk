/* expect: case value 16689 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case '\1011':               /* \101 and then 1, GCC's ('A' << 8) | '1' */
    case 16689:
        break;
    }
    return 0;
}
