/* options: -std=gnu11 */
/* expect: 'break' outside a loop or a switch */
/* The block of a statement expression is checked as any other: break needs a loop around it. */
void f(void)
{
    ({ break; });
}
