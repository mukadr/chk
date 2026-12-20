/* options: -std=gnu11 */
/* expect: 'a' is an automatic object, which can't be in an address space of its own */
/* Nor an array of them, whose elements carry the qualifier. */
void g(void) { __seg_fs int a[2]; }
