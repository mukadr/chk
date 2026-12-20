/* options: -std=gnu11 */
/* GNU C's typeof names the type in its parentheses, as a typedef name would: __typeof_unqual__ drops its qualifiers, also those of an array's elements. */
typedef const int CI;
typeof(int *) a, b;
__typeof__(CI) c = 1;
const __typeof(long) d = 2;
__typeof_unqual__(const int [3]) e;
__typeof_unqual(CI) f;
typeof(struct P { int x, y; }) g;
struct P h;
int n = sizeof(typeof(char[4]));
void k(void) { typeof(int) i = (typeof(int)) 0; }
void m(void) { e[0] = 1; f = 2; }        /* no longer const */
