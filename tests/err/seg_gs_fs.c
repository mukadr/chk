/* options: -std=gnu11 */
/* expect: mixes pointers to different address spaces */
/* Nor is gs's fs's. */
__seg_gs int *p;
__seg_fs int *q;
void g(void) { p = q; }
