/* expect: expected ':', found '...' */
/* C has no case ranges: they are GNU C's. */
void f(int i)
{
    switch (i) {
    case 1 ... 3:
        break;
    }
}
