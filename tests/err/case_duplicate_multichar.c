/* expect: case value 24930 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case 'ab':                  /* GCC's: ('a' << 8) | 'b' */
    case 24930:
        break;
    }
    return 0;
}
