/* options: -std=gnu11 */
/* expect: case value 1 is already used on line 8 */
/* The folded value is the address, so it can repeat another case's. */
struct T;
int f(unsigned long v)
{
    switch (v) {
    case (unsigned long)((struct T *)1):
    case 1:
        return 1;
    }
    return 0;
}
