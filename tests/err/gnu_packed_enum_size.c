/* options: -std=gnu11 */
/* expect: static assertion failed: "packed" */
/* The size of a packed enum is known: 1, not an int's 4. */
enum __attribute__((packed)) A { A0, A1 };
_Static_assert(sizeof (enum A) == 4, "packed");
