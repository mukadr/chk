/* options: -std=gnu11 */
/* A macro can temporarily hide a GNU keyword, even after the parser has seen it. */
int x;
typeof(x) y;
#define typeof(x) int
typeof(undeclared) z;
#undef typeof
#define JOIN(a, b) a ## b
JOIN(type, of)(x) w;
