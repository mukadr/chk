/* options: -std=gnu11 */
/* expect: static assertion failed: "struct" */
/* aligned on a struct raises its alignment, and its size is rounded up to it: 16, not 1. */
struct S { char c; } __attribute__((aligned(16)));
_Static_assert(sizeof (struct S) == 1, "struct");
