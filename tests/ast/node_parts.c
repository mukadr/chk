/* options: -std=gnu11 */
/*
 * Expressions and statements are nodes without the fields only declarations
 * use; these are the places that reach a node of each size.
 */
static inline int f(int, ...);              /* ... ends a parameter list, and has no storage class */
enum e { A = 1 };                           /* an enumerator */
struct s { int m : 3; } __attribute__((packed));    /* a tag and a field */
typedef int t __attribute__((aligned(8)));  /* a typedef */
int g(int x)
{
    register int y = x;
    y += A;                                 /* a compound assignment */
    switch (y) {
    case 1:
        y++;
        __attribute__((fallthrough));       /* an empty statement with attributes */
    default:
        asm volatile ("" : : "r" (y));      /* an asm statement */
    }
    return y + (int) sizeof (struct s);     /* a type name */
}
