/* expect: 'x' is declared again with another type: the first is on line 2 */
int x;

void f(void)
{
    extern int x(void);         /* a variable and a function */
}
