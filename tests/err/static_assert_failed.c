/* expect: static assertion failed: "two pieces" */
/* The message is reported with its pieces joined, as one string. */
_Static_assert(1 + 1 == 3, "two" " pieces");
