/* options: -std=gnu11 */
/* expect: expected ';' or a declaration after attributes, found 'x' */
/* After a case label too, only ; takes them: GCC takes other statements for some attributes only. */
void f(int x) { switch (x) { case 1: __attribute__((hot)) x++; } }
