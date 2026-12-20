/* expect: the type name has [*], which only a parameter of a function declaration can have */
void f(void)
{
    int s = sizeof (int [*]);           /* C99 6.7.5.2p4; GCC only warns: '[*]' not in a declaration */
    (void) s;
}
