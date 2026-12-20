/* options: -std=gnu11 */
/* expect: mixes pointers to different address spaces */
/* Nor the other way. */
__seg_gs int *p;
int *q;
void g(void) { p = q; }
