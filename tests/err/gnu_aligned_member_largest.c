/* options: -std=gnu11 */
/* expect: static assertion failed: "largest" */
/* Of several aligned on a member, the largest counts: i at 16, not 4. */
struct S { char c; int i __attribute__((aligned(16))) __attribute__((aligned(4))); };
_Static_assert(__builtin_offsetof (struct S, i) == 4, "largest");
