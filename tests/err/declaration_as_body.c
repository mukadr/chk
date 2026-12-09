/* expect: expected a statement, found a declaration */
/* the body of an if must be a statement; T * x; is a declaration, since T is a type */
typedef int T;

void f(int c)
{
    if (c)
        T * x;
}
