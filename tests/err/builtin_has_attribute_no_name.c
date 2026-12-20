/* options: -std=gnu11 */
/* expect: expected the name of an attribute, found '1' */
/* The second operand is an attribute, not an expression. */
int w;
int x = __builtin_has_attribute(w, 1);
