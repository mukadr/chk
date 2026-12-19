/* expect: 'K' undeclared */
int n = sizeof (void (*)(struct B { int b[K]; }));      /* a parameter inside a type name */
