/* expect: the type name has static or a qualifier in brackets, which only a parameter's outermost array can have */
int s = sizeof (int [static 3]);
