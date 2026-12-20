/* expect: 'z' is not a member of 'struct P' */
struct P { int x, y; };
struct P p = { .z = 1 };
