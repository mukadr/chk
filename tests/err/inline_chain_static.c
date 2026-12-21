/* expect: 'counter' has internal linkage, which the inline definition of 'f', of external linkage, can't refer to */
/* Every one of f's four declarations, with others between, is inline and none extern, so its body is an inline definition. */
static int counter;
inline int f(void);
int unrelated(void);
inline int f(void) { return counter; }
int another;
inline int f(void);
inline int f(void);
