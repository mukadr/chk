/* expect: an array of incomplete type 'struct S' */
struct S *(*p)[2][3];           /* an array of pointers is fine */
struct S (*q)[2][3];            /* an array of arrays of S is not: the inner one is checked too */
