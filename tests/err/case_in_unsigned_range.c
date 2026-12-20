/* options: -std=gnu11 */
/* expect: case value 7 is already used on line 7 */
/* In an unsigned switch, 0 ... 0xffffffff is every value. */
void f(unsigned u)
{
    switch (u) {
    case 0 ... 0xffffffff:
    case 7:
        break;
    }
}
