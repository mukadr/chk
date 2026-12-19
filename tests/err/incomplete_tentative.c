/* expect: 's' has incomplete type 'struct S', which no body in the file completes */
struct S s;                     /* fine until the end of the file, which gives S no body */
