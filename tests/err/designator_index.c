/* expect: designated initializers are not C89 */
/* naming the element to initialize is C99, in an inner list too */
int m[2][2] = { { 1, 2 }, { [1] = 4 } };
