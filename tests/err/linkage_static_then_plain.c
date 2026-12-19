/* expect: 'x' has external linkage here, but internal linkage on line 2 */
static int x;
int x;                          /* an object at file scope with no storage class is external */
