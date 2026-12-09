/* expect: expected expression, found 'static' */
/* a type name takes no storage class: static doesn't start a type, so this is no type name */
int x = sizeof (static int);
