/* expect: the value of enumerator 'E' must be an integer constant expression */
/* The size of a variable length array is known only as the program runs. */
void f(int n)
{
    enum { E = sizeof (char [n]) };
}
