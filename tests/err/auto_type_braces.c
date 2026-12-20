/* options: -std=gnu11 */
/* expect: expected an expression, as '__auto_type' takes no brace list, found '{' */
/* A brace list has no type of its own to give. */
__auto_type x = { 1 };
