/* expect: case value -1 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case '\xff':                /* a plain char is signed on x86_64 */
    case -1:
        break;
    }
    return 0;
}
