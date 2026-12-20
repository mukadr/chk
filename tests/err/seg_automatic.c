/* options: -std=gnu11 */
/* expect: 'y' is an automatic object, which can't be in an address space of its own */
/* A local lives on the stack, in no segment of its own. */
void g(void) { __seg_gs int y; }
