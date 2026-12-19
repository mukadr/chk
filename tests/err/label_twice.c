/* expect: label 'retry' is defined twice in one function: the first is on line 5 */
int f(int n)
{
    if (n > 0) {
    retry:
        n--;
    }
    while (n < 10) {
    retry:                  /* a label's scope is the whole function, not its block */
        n++;
    }
    return n;
}
