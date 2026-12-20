/* options: -std=gnu11 */
/* expect: 'v' has type void, which no object can have */
/* A void value makes a void object, which C has none of. */
void f(void);
void g(void) { __auto_type v = f(); }
