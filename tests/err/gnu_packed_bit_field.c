/* options: -std=gnu11 */
/* expect: static assertion failed: "bit-field" */
/* A packed bit-field never moves to a unit of its type: b at bit 5, the struct 5 bytes, not 8. */
struct S { int a : 5; int b : 30; } __attribute__((packed));
_Static_assert(sizeof (struct S) == 8, "bit-field");
