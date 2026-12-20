/* expect: 'x' has type void, which no object can have */
typedef const void V;
void f(void)
{
    V x;
}
