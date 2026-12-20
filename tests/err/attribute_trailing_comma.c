/* options: -std=gnu11 */
/* expect: expected expression, found ')' */
/* An attribute may be empty, but not one of its arguments. */
__attribute__((aligned(8,))) int x;
