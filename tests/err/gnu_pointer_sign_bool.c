/* options: -std=gnu11 */
/* expect: the assignment mixes pointers to different types */
/* _Bool has no signedness to differ in. */
_Bool *pb;
unsigned char *puc;
void f(void) { pb = puc; }
