/* options: -std=gnu11 */
/* GNU C allows an array of size 0, as GCC has it, anywhere an array may stand: the kernel's int a[0]. */
int a[0];
struct S { int n; int z[0]; int m; };   /* not only last, as a flexible array member must be */
struct T { int z[0]; };                 /* nor after another member */
int d[0][3], e[3][0];
int x[] = {};                           /* an empty list makes one too */
void f(void)
{
    int c[0];
}
