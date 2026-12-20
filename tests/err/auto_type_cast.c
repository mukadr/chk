/* options: -std=gnu11 */
/* expect: '__auto_type' needs an object declared with an initializer */
/* Nor a type name. */
int x = (__auto_type) 1;
