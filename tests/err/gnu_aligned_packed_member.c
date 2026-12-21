/* options: -std=gnu11 */
/* expect: static assertion failed: "packed" */
/* On a packed member aligned gives its alignment exactly: i at 2, neither 1 nor 4. */
struct S { char c; int i __attribute__((packed, aligned(2))); };
_Static_assert(__builtin_offsetof (struct S, i) == 1, "packed");
