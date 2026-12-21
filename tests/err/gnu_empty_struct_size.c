/* options: -std=gnu11 */
/* expect: static assertion failed: "empty" */
/* An empty struct, which GNU C allows, has size 0. */
struct I { };
_Static_assert(sizeof (struct I) == 1, "empty");
