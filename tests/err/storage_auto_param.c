/* expect: 'x' can't be declared 'auto': a parameter takes only register */
void f(auto int x)                      /* in a definition too */
{
}
