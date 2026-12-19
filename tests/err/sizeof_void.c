/* expect: sizeof can't be applied to an incomplete type */
void v(void);
void f(void)
{
    (void) sizeof v();          /* void is incomplete */
}
