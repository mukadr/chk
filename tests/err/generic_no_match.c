/* expect: '_Generic' has no association of its controlling expression's type, nor a default */
/* An int selects neither long nor anything else. */
int i;
int x = _Generic(i, long: 1);
