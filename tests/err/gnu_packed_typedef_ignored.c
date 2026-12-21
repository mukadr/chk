/* options: -std=gnu11 */
/* expect: static assertion failed: "ignored" */
/* GCC ignores packed on a typedef, so i is 4-aligned and the struct is 8 bytes, not 5; its size is known. */
typedef int pint __attribute__((packed));
struct H { char c; pint i; };
_Static_assert(sizeof (struct H) == 5, "ignored");
