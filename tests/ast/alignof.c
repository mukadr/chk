/* C11's _Alignof of a type name: a size_t, whose value waits for the layout of types, as sizeof's does; of a variable length array too, as its elements' alignment is fixed. */
struct P { char c; double d; };
int a = _Alignof(long);
static unsigned long b = _Alignof(struct P) + 1;
void g(int n) { int c = _Alignof(int [n]); int d = _Alignof(char [4]); }
char buf[_Alignof(double)];             /* an integer constant expression, as an array size */
