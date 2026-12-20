/* options: -std=gnu11 */
/* expect: '__auto_type' needs an object declared with an initializer */
/* Nor does a parameter. */
void f(__auto_type x);
