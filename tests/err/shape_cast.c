/* expect: the type name is a function returning an array, which C doesn't allow */
void *v = (int (*)(void)[3]) 0;
