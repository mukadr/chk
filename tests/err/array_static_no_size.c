/* expect: expected expression, found ']' */
/* static in array brackets promises a size, so one must be given */
void f(int x[static]);
