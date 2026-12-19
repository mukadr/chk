/* expect: an array of incomplete type 'struct S' */
void f(struct S a[]);           /* the array is adjusted to a pointer, but must be valid first */
