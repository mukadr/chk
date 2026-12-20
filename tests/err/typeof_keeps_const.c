/* options: -std=gnu11 */
/* expect: '=' can't change a const object */
/* typeof keeps the qualifiers of the type it names; only __typeof_unqual__ drops them. */
typedef const int CI;
__typeof__(CI) c = 1;
void f(void) { c = 2; }
