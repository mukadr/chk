/* expect: case value 0 is already used on line 5 */
int g(unsigned x)
{
    switch (x) {
    case 4294967295u + 1:       /* unsigned arithmetic wraps */
    case 0:
        break;
    }
    return 0;
}
