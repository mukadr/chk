/* Array declarators: each [] suffix makes an array of the type built so far. */
typedef int Row[3];
typedef int *Ptrs[3];

int a[10];
int m[2][3];        /* an array of 2 arrays of 3 ints: the first size is the outermost */
int *ap[4];         /* the stars apply first: an array of 4 pointers to int */
int b[];            /* the size may be left out */
char s[' '], *t, u[2];  /* each declarator has its own suffixes */
Row r;              /* a typedef name for an array type */
Row *rp;            /* a pointer to an array: the dump needs parentheses, int (*rp)[3] */
Row rr[2];          /* an array of arrays: int rr[2][3] */
Ptrs *pp;           /* a pointer to an array of pointers: int *(*pp)[3] */

void f(void)
{
    long n[1], x;
}
