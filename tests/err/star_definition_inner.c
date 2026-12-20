/* expect: 'a' has [*], which a parameter of a function definition can't have */
void f(int n, int a[][*])               /* at any level of the parameter's type */
{
}
