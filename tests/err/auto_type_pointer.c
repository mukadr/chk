/* options: -std=gnu11 */
/* expect: '__auto_type' declares a name alone, with no '*', '[' or '(' around it */
/* The type is the initializer's: a declarator can't build on it. */
int g;
__auto_type *p = &g;
