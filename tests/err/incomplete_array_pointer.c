/* expect: an array of incomplete type 'struct S' */
struct S (*p)[3];               /* a pointer to an array: the array's element must be complete */
