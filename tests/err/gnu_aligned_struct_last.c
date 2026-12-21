/* options: -std=gnu11 */
/* expect: static assertion failed: "last" */
/* Of several aligned on a struct, a type, the last counts, as on a typedef: 4, not 16. */
struct S { char c; } __attribute__((aligned(16))) __attribute__((aligned(4)));
_Static_assert(_Alignof (struct S) == 16, "last");
