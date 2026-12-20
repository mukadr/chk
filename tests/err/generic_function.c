/* expect: a '_Generic' association can't have a function type */
/* Nor a function type: a function converts to a pointer. */
int i;
int x = _Generic(i, void (void): 1, default: 2);
