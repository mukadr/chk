/* expect: parameter 's' has incomplete type 'struct S' */
struct S;                       /* the file's S, which the parameter means */

void f(struct S s)              /* its body further down comes too late */
{
}

struct S { int x; };
