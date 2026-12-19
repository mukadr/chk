/* expect: case value -1 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case ~0u:                   /* 4294967295, converted to int */
    case -1:
        break;
    }
    return 0;
}
