/* options: -std=gnu11 */
/* expect: '__auto_type' needs an object declared with an initializer */
/* Nor a member. */
struct S { __auto_type m; };
