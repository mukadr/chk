/* expect: argument 1 of 'takes' mixes types that don't convert to each other */
struct S { int x; };
void takes(struct S s);
void f(void) { takes(1); }
