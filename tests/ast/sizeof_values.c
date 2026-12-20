/* sizeof is a constant whose value is known where the type needs no struct's layout: a basic type's or a pointer's size is the target's, an array's that times its length; the dump shows them as enumerators' values. */
struct S { int x; };
enum {
    INT = sizeof (int),                 /* 4 */
    LONG = sizeof (long),               /* 8 on x86_64 */
    PTR = sizeof (char *),              /* 8 */
    ARR = sizeof (short [3][5]),        /* 30 */
    PARR = sizeof (int (*)[100]),       /* a pointer, whatever it points to: 8 */
    STR = sizeof "abc",                 /* char [4]: 4 */
    LD = sizeof (long double),          /* 16 */
    ST = sizeof (struct S),             /* waits for the layout of structs */
    STA = sizeof (struct S [2]),        /* so does an array of them */
    LEN = sizeof (char [sizeof (struct S)])     /* and one whose length waits */
};
int buf[sizeof (long) == 8 ? 1 : -1];   /* an array size: 1 */
_Static_assert(sizeof (int) == 4 && sizeof (void *) == 8, "x86_64");
