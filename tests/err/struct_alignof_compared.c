/* options: --target=i386-linux */
/* expect: static assertion failed: "alignment" */
/* A struct is as aligned as its most aligned member: 4 on i386, where a long double is 4-aligned. */
struct G { char c; long double ld; };
_Static_assert(_Alignof (struct G) == 16, "alignment");
