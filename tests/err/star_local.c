/* expect: 'p' has [*], which only a parameter of a function declaration can have */
void f(void)
{
    int (*p)[*];
}
