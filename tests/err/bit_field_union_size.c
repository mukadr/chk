/* options: --target=x86_64-linux */
/* expect: static assertion failed: "union" */
/* A union's bit-field is as big as its bytes: 33 bits are 5, rounded up to a long long's alignment, 8. */
union U { long long a : 33; char b; };
_Static_assert(sizeof (union U) == 5, "union");
