/* options: -std=gnu11 */
/* expect: static assertion failed: "member" */
/* aligned raises a member's alignment: i at 8, not 4. */
struct S { char c; int i __attribute__((aligned(8))); };
_Static_assert(__builtin_offsetof (struct S, i) == 4, "member");
