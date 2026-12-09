/* expect: expected expression, found '}' */
/* a brace list needs at least one initializer: { } is GNU C and C23, not C89 */
int a[2] = { };
