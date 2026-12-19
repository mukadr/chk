/* expect: case value -4 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case -8 >> 1:               /* GCC's: copies of the sign come in */
    case -4:
        break;
    }
    return 0;
}
