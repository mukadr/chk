/* options: -std=gnu11 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* The arm ?: takes must still be a constant: g isn't one, so the call is 0, and g is taken. */
int g;
enum { E = __builtin_constant_p(g) ? 1 : g };
