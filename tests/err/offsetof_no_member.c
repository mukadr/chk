/* expect: expected identifier, found '.' */
/* the member designator starts with a name, not a '.' as in an initializer */
struct P { int x; };
unsigned long o = __builtin_offsetof(struct P, .x);
