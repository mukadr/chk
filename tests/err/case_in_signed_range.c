/* options: -std=gnu11 */
/* expect: case value 1 is already used on line 7 */
/* In a signed switch, -2 ... 2 runs through 0, which unsigned order would take for an empty range. */
void f(int i)
{
    switch (i) {
    case -2 ... 2:
    case 1:
        break;
    }
}
