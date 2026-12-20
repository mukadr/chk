/* expect: a parameter of 'g' has no name, which a function definition needs */
int (*g(int))(int)                      /* g's own parameter, not the inner (int) */
{
    return 0;
}
