/* options: --target=i386-linux */
/* expect: static assertion failed: "flexible" */
/* A flexible array member adds its alignment and no size: 4 on i386. */
struct F { int n; double f[]; };
_Static_assert(sizeof (struct F) == 8, "flexible");
