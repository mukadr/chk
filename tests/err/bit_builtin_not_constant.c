/* options: -std=gnu11 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* A built-in on bits is folded only when its argument is a constant. */
unsigned g;
enum { E = __builtin_clz(g) };
