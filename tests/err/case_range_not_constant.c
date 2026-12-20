/* options: -std=gnu11 */
/* expect: a case value must be an integer constant expression */
/* Each end of a range is an integer constant expression. */
void f(int i, int n)
{
    switch (i) {
    case 1 ... n:
        break;
    }
}
