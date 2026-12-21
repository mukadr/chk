/* options: -std=gnu11 */
/* expect: static assertion failed: "align" */
/* An attribute whose name only begins aligned's is not aligned: GCC ignores align, so an int is 4-aligned. */
typedef int d __attribute__((align(16)));
_Static_assert(_Alignof(d) == 16, "align");
