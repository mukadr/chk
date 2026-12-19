/* expect: '++' needs a real number or a pointer */
void f(double _Complex z)
{
    z++;                /* C99 leaves complex numbers out; GCC allows it as an extension */
}
