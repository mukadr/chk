/* expect: '+' needs numbers, or a pointer and an integer */
/* An association not selected is checked all the same. */
int i;
int x = _Generic(i, int: 1, long: "s" + 1.0);
