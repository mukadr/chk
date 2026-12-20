/* options: -std=gnu11 */
/* expect: '__auto_type' needs an object declared with an initializer */
/* A typedef has no initializer to take a type from. */
typedef __auto_type T;
