/* A bit-field has an integer type, as GCC allows any, and a width of up to its type's bits. */
enum E { A, B };
typedef unsigned U;
struct S {
    int a : 32;                 /* all of an int */
    unsigned u : 1;
    signed s : 2;
    _Bool b : 1;                /* all of a _Bool */
    char c : 8;
    short sh : 16;
    long long ll : 64;
    enum E e : 2;
    const U cu : 3;             /* through a typedef, with a qualifier */
    int : 0;                    /* a width of zero, with no name, ends the unit */
    int : 5;
    int z : 1 || 1 / 0;         /* 1: the division is never evaluated */
    int w : sizeof (int);       /* sizeof's value waits for the layout of types */
    int x : 2147483647u - 2147483615u;  /* 32, of any integer type */
};
