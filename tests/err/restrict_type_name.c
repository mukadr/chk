/* expect: the type name has restrict on a type that is no pointer to an object, which C doesn't allow */
int s = sizeof (restrict int);
