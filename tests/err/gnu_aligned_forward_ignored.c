/* options: -std=gnu11 */
/* expect: static assertion failed: "ignored" */
/* GCC ignores aligned and packed on a declaration of a tag without its body: the struct is laid out as its body says, 1-aligned, and that is known. */
struct __attribute__((aligned(16))) S;
struct S { char c; };
_Static_assert(_Alignof (struct S) == 16, "ignored");
