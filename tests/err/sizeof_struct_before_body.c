/* expect: sizeof can't be applied to an incomplete type */
struct S;
unsigned long n = sizeof (struct S);
struct S { int x; };            /* too late */
