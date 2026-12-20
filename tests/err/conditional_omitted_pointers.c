/* options: -std=gnu11 */
/* expect: '?:' has pointers to different types */
/* The condition is the value, so its type must go with the other's. */
int *p;
long *q;
void f(void) { (void) (p ?: q); }
