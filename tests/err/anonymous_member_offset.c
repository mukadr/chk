/* options: --target=x86_64-linux */
/* expect: static assertion failed: "anonymous" */
/* A member of an anonymous struct is at its offset in it, plus the anonymous struct's: c is at 8 + 8. */
struct E { int a; struct { char b; long c; }; };
_Static_assert(__builtin_offsetof (struct E, c) == 8, "anonymous");
