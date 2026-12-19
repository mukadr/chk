/* expect: case value 233 is already used on line 5 */
int g(int x)
{
    switch (x) {
    case L'é':                  /* a wide character is its code, here U+00E9 */
    case 233:
        break;
    }
    return 0;
}
