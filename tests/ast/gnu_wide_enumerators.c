/* options: -std=gnu11 */
/* In GNU C an enumerator's value may be one no int has, as GCC has it: the enum takes the first type that holds all its values, unsigned if none is negative, and each enumerator has that type; an enum whose values all fit an int is as in C. */
enum A { A0 = 0x80000000 };             /* unsigned int */
enum B { B0 = 0x80000000, B1 = -1 };    /* long */
enum C { C0 = 0xffffffffffffffffUL };   /* unsigned long */
enum D { D0 = 1, D1 = 0x100000000 };    /* unsigned long, D0 too */
enum E { E0 = 0x7fffffff, E1 };         /* one more than the largest int: unsigned int */
enum F { F0 = -1, F1 = 0x80000000 };    /* long */
enum G { G0 = 0x80000000, G1 = 5 };     /* unsigned int, G1 too */
enum H { H0 = 1U << 31, H1 = H0 >> 1 }; /* an enumerator used inside its body, an unsigned int */
enum I { I0 = -1, I1, I2 };             /* as in C: int */
enum J { J0 = -1, J1 = -0x80000001L };  /* the least value, not the first, makes it long */
enum K { K0 = (enum D) 0x100000000 > 1 };   /* a conversion to enum D keeps 64 bits: 1 */
int f(void)
{
    A0 + 0;
    B1 + 0;
    D0 + 0;
    (enum F) 0 + 0;
    return G1 + I2;
}
