/* expect: 'q' has restrict on a type that is no pointer to an object, which C doesn't allow */
int restrict *q;                        /* on the int pointed to */
