/* options: -std=gnu11 */
/* GNU C's __builtin_constant_p is an integer constant, as GCC folds it: 1 for an arithmetic constant or a string, 0 for anything else, an address or a variable among them. On it, ?: may have anything in the arm it doesn't take, as the kernel's ilog2 has a call there. */
unsigned __ilog2_u32(unsigned);
int g;
int arr[3];
struct S { int a; };
enum {
    NUMBER = __builtin_constant_p(3 + 4),       /* 1 */
    FLOATING = __builtin_constant_p(1.5),       /* 1 */
    STRING = __builtin_constant_p("abc"),       /* 1 */
    SIZE = __builtin_constant_p(sizeof (struct S)), /* 1: a constant, though its value waits */
    TAKEN = __builtin_constant_p(0 ? g : 2),    /* 1: only the arm taken counts */
    VARIABLE = __builtin_constant_p(g),         /* 0 */
    ADDRESS = __builtin_constant_p(&g),         /* 0 */
    ARRAY = __builtin_constant_p(arr),          /* 0 */
    DIVISION = __builtin_constant_p(1 / 0),     /* 0 */
    COMMA = __builtin_constant_p((0, 3)),       /* 0 */
    NESTED = __builtin_constant_p(__builtin_constant_p(g))  /* 1 */
};
#define ilog2(n) (__builtin_constant_p(n) ? ((n) < 2 ? 0 : 63 - __builtin_clzll(n)) : __ilog2_u32(n))
struct locks {
    int m[1 << (__builtin_constant_p(32) ? 5 : __ilog2_u32(32))];  /* a fixed size, not a variable one */
};
static int scaled = __builtin_constant_p(g) ? 0 : 1;   /* a constant initializer */
