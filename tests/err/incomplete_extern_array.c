/* expect: 'a' is an array of incomplete type 'struct S' */
extern struct S a[];            /* even in an extern declaration */
struct S { int x; };
