/* C99: in a parameter's array brackets, static, qualifiers, and [*] for a variable length array. */
void a(int x[static 3]);                /* at least 3 elements */
void b(int x[const 3]);                 /* x itself is const: int *const x */
void c(int x[volatile static 4]);       /* qualifiers before static too */
void d(int x[static const restrict 5]);
void e(int x[const]);                   /* qualifiers with no size */
void f(int n, int x[*]);                /* a VLA, in a prototype that names no size */
void g(int x[const *]);
void h(int [static 2]);                 /* unnamed */
void i(int m[static 2][3], int *p[*m[0]]); /* only the outermost; [*m[0]] is a size, not [*] */
typedef int A[3];
void j(const A x);                      /* a typedef's array: const goes to the elements, as before */
typedef int B[const 3];                 /* only valid where it ends up on a parameter: semantic */
void l(volatile B x);                   /* the elements get volatile; the brackets keep their const */
void k(int x[static 3])
{
}
