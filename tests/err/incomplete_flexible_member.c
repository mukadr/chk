/* expect: 'a' is an array of incomplete type 'struct T' */
struct S {
    int n;
    struct T a[];               /* a flexible array's element must be complete too */
};
