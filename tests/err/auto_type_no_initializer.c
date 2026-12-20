/* options: -std=gnu11 */
/* expect: '__auto_type' needs an object declared with an initializer */
/* __auto_type takes its type from the initializer, so there must be one. */
__auto_type x;
