/* options: -std=gnu11 */
/* expect: static assertion failed: "not lowered" */
/* On a member that isn't packed, aligned never lowers its alignment: i stays at 4, not 1. */
struct S { char c; int i __attribute__((aligned(1))); };
_Static_assert(__builtin_offsetof (struct S, i) == 1, "not lowered");
