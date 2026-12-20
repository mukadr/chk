/* expect: a parameter of 'f' has no name, which a function definition needs */
int f(int a, char *)
{
    return a;
}
