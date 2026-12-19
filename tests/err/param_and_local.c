/* expect: 'x' is declared twice in one scope: the first is on line 2 */
int f(int x)
{
    int x = 0;      /* the body's block is the parameters' scope, not one inside it */
    return x;
}
