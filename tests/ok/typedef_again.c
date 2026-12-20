/* A typedef name may be declared again as a typedef of the same type (C11 6.7p3), as the kernel's headers do with kernel_ulong_t: spelled another way, or in a block, too. */
typedef int T;
typedef int T;
typedef unsigned long U;
typedef unsigned long int U;        /* the same type, spelled another way */
typedef int A[3];
typedef int A[3];
typedef struct S S;
typedef struct S S;
typedef int F(int, ...);
typedef int F(int, ...);
typedef int G();
typedef int G();                    /* () in both */
typedef int *const P;
typedef int *const P;
void f(void)
{
    typedef char C;
    typedef char C;
}
