/* expect: '~' needs an integer operand */
void f(double _Complex z)
{
    ~z;                 /* GCC's conjugate, an extension: C99 takes integers only */
}
