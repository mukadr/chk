/* expect: static assertion failed: "int is no 8 bytes" */
/* sizeof of a basic type is known now, so the assertion is checked. */
_Static_assert(sizeof (int) == 8, "int is no 8 bytes");
