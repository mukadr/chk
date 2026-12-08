/* A qualifier on a typedef name qualifies the type the name stands for. */
typedef int T;
typedef int *P;
typedef int A[3];
typedef char *M[2][4];

const T c;                  /* const int */
T const tc;                 /* the qualifier may follow the name */
const T *p;                 /* a pointer to const int */
const P cp;                 /* int *const: the pointer is const, not the int */
volatile P const vp;        /* qualifiers on both sides of the name */
const A a;                  /* an array is not qualified: its elements are */
const M m;                  /* down through both arrays: char *const m[2][4] */

void f(T const n, const P);

int main(void)
{
    const T x;

    return x + *(const P) 0;
}
