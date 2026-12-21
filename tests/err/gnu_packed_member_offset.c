/* options: -std=gnu11 */
/* expect: static assertion failed: "member" */
/* A packed member is 1-aligned, the others not: i at 1, l at 8. */
struct S { char c; int i __attribute__((packed)); long l; };
_Static_assert(__builtin_offsetof (struct S, l) == 5, "member");
