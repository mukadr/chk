/* options: --target=x86_64-linux */
/* expect: static assertion failed: "offset" */
/* The offset of a path is known: the member's, plus each index times its element's size, 8 + 2 * 16 + 1. */
struct T { int x; struct { char y[4]; double z; } in[3]; };
_Static_assert(__builtin_offsetof (struct T, in[2].y[1]) == 29, "offset");
