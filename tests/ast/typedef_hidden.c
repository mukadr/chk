/* An ordinary name hides a typedef name from an outer scope, as another typedef would. */
typedef int T;
typedef char *S;

void f(void)
{
    long T, x;      /* from here to the '}', T is a variable */
    S S;            /* the type S, then a variable S that hides it */

    T = 1;          /* so this is an expression statement */
    S = 0;
    T * x;          /* and this is a multiplication, not a declaration of x */
}

T g(void);          /* the block is over: T is a type again */
