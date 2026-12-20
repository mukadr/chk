/* expect: expected type or 'default', found '1' */
/* An association starts with a type or default. */
int i;
int x = _Generic(i, 1: 2);
