/* expect: a bit-field's width, 2, is more than the 1 bits of '_Bool' */
struct S { _Bool b : 2; };      /* a _Bool's one bit, though it takes a byte */
