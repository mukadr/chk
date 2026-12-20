/* options: -std=gnu11 */
/* expect: 'missing' undeclared */
/* The expression asked about is checked. */
int x = __builtin_has_attribute(missing, unused);
