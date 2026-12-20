/* options: -std=gnu11 */
/* expect: case range 3 ... 5 overlaps the case on line 7 */
/* Both ends belong to a range, so two that share one overlap. */
void f(int i)
{
    switch (i) {
    case 1 ... 3:
    case 3 ... 5:
        break;
    }
}
