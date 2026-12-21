/* options: --target=x86_64-linux */
/* expect: static assertion failed: "union" */
/* A union is as big as its biggest member, rounded up to its alignment: 5 rounded up to 2. */
union V { char c[5]; short s; };
_Static_assert(sizeof (union V) == 5, "union");
