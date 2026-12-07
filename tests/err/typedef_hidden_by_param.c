/* expect: expected ';', found 'y' */
/* the parameter T hides the typedef in the function's body */
typedef int T;

void f(int T)
{
    T y;
}
