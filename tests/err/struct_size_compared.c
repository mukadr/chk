/* options: --target=i386-linux */
/* expect: static assertion failed: "size" */
/* The size is known: 16 on i386, where a double is 4-aligned in a struct, not 24 as on x86_64. */
struct B { char c; double d; char e; };
_Static_assert(sizeof (struct B) == 24, "size");
