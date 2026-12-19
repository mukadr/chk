/* expect: 'f' is declared again with another type: the first is on line 2 */
int f(int a);
int f(unsigned a)               /* a definition must agree with the prototype before it */
{
    return a;
}
