/* restrict qualifies a pointer to an object, at any level; inline goes on a function. */
typedef int *P;
int *restrict p;
void *restrict v;
int *restrict *pp;                      /* a pointer to a restrict pointer */
restrict P r;                           /* the typedef is a pointer */
struct S { int *restrict m; };
int s = sizeof (int *restrict);
void g(int *restrict a, int b[restrict 3]);     /* in brackets, it goes on the pointer the array becomes */
static inline int square(int x)
{
    return x * x;
}

void h(void)
{
    int *q = (int *restrict) 0;
    inline int local(void);             /* a function declared in a block may be inline */

    (void) q;
}
