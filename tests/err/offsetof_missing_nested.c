/* expect: 'q' is not a member of 'struct P' */
struct P { int x; };
struct T { struct P p; };
unsigned long n = __builtin_offsetof(struct T, p.q);    /* looked up in p's struct, not T */
