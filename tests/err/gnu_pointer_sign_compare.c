/* options: -std=gnu11 */
/* expect: '==' compares pointers to different types */
/* A comparison keeps its rule, as chk has it: GCC converts so only as if by assignment, and only warns here. */
int *pi;
unsigned *pu;
int f(void) { return pi == pu; }
