/* expect: 'self' has incomplete type 'struct S' */
struct S {
    int x;
    struct S self;              /* S is incomplete until its '}' */
};
