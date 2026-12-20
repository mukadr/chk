/* options: --target=x86_64-linux -funsigned-char */
/* expect: case value 255 is already used on line 7 */
/* With -funsigned-char, (char) 255 is 255, not -1, so the two cases clash. */
int f(int x)
{
    switch (x) {
    case 255:
    case (char) 255:
        return 1;
    }
    return 0;
}
