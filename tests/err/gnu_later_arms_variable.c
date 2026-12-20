/* options: -std=gnu11 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* Whichever arm the layout picks, neither is a constant here. */
struct S { int a[3]; };
int g, h;
enum { E = sizeof(struct S) == 12 ? g : h };
