/* options: -std=gnu11 */
/* expect: mixes pointers to different address spaces */
/* A pointer into the gs segment isn't a generic one. */
__seg_gs int *p;
int *q;
void g(void) { q = p; }
