/* options: --target=x86_64-linux */
/* expect: static assertion failed: "moved" */
/* b would span two ints from bit 5, so it starts at the next: the struct is 8 bytes, not 5 rounded up to 4. */
struct S { int a : 5; int b : 30; };
_Static_assert(sizeof (struct S) == 4, "moved");
