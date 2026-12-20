/* options: -std=gnu11 */
/* expect: case range 1 ... 3 overlaps the case on line 7 */
/* A range over an earlier value. */
void f(int i)
{
    switch (i) {
    case 2:
    case 1 ... 3:
        break;
    }
}
