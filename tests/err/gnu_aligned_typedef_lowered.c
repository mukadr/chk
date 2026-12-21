/* options: -std=gnu11 --target=i386-linux */
/* expect: static assertion failed: "lowered" */
/* On a typedef, aligned lowers the alignment too: 2, not 4. */
typedef int i2 __attribute__((aligned(2)));
_Static_assert(_Alignof(i2) == 4, "lowered");
