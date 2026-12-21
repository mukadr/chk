/* options: -std=gnu11 */
/* expect: static assertion failed: "typedef" */
/* packed beats an aligned typedef: v at 1, not 8. */
typedef unsigned long long au64 __attribute__((aligned(8)));
struct S { char c; au64 v; } __attribute__((packed));
_Static_assert(__builtin_offsetof (struct S, v) == 8, "typedef");
