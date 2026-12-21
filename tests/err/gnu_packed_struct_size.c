/* options: -std=gnu11 */
/* expect: static assertion failed: "packed" */
/* A packed struct's members are 1-aligned: 1 + 4, not 8. */
struct S { char c; int i; } __attribute__((packed));
_Static_assert(sizeof (struct S) == 8, "packed");
