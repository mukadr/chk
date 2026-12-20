/* options: -std=gnu11 */
/* GNU C on x86: __seg_gs and __seg_fs qualify a type as const does, putting an object in that segment's address space. */
int __seg_gs *p;                        /* a pointer into the gs segment */
__seg_fs int x;                         /* an object in the fs one */
extern const __seg_gs unsigned long off;
__seg_gs int table[4];                  /* an array's elements are where its qualifiers go */
int f(void)
{
    static __seg_gs int counter;        /* a static object may be in one */
    extern __seg_fs int other;
    __seg_gs int *q = p;                /* the same address space */
    return *q + *(__seg_gs int *) 8 + sizeof (__seg_gs const int) + counter + other + table[1] + x + off;
}
