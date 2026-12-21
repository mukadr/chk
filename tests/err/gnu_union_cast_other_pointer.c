/* options: -std=gnu11 */
/* expect: a cast must be to void or to a scalar type: a number or a pointer */
/* A char * is no member's type, though it would convert to the const char * by assignment. */
union U { long l; const char *s; };
char *text;
void f(void) { union U u = (union U)text; }
