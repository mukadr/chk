/* expect: '__builtin_has_attribute' undeclared */
/* expect: 'unused' undeclared */
/* __builtin_has_attribute is GNU C's: in C it is a name, as any other. */
int w;
int x = __builtin_has_attribute(w, unused);
