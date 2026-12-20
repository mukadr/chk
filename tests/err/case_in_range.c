/* options: -std=gnu11 */
/* expect: case value 2 is already used on line 7 */
/* A value inside an earlier range is used already. */
void f(int i)
{
    switch (i) {
    case 1 ... 3:
    case 2:
        break;
    }
}
