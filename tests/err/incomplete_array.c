/* expect: 'a' is an array of incomplete type 'struct S' */
struct S a[3];                  /* an array's element must be complete, even at file scope */
struct S { int x; };
