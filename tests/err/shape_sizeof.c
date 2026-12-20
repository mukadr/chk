/* expect: the type name is a function returning an array, which C doesn't allow */
int s = sizeof (int (*)(void)[3]);
