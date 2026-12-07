/* A parameter name hides a typedef name until the end of its function. */
typedef int T;

void f(T T)         /* the type T, then a parameter T that hides it */
{
    T = 1;          /* so this is an expression statement */
    T * T;          /* and this is a multiplication, not a declaration */
}

void g(char *T);    /* a prototype's parameters have a scope too */

T h(T x)            /* both scopes are over: T is a type again */
{
    T y;
}
