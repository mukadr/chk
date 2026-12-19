/* expect: a parameter of 'f' has incomplete type 'union U' */
void f(int n, union U)          /* the error is at f: the parameter has no name to point at */
{
}
