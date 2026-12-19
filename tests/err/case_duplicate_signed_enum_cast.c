/* expect: case value -1 is already used on line 6 */
enum N { N0 = -1 };             /* a negative value: int */
int g(long x)
{
    switch (x) {
    case -1:
    case (enum N) -1:           /* an int's -1 stays -1 in a long */
        break;
    }
    return 0;
}
