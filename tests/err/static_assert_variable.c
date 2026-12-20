/* expect: the expression of '_Static_assert' must be an integer constant expression */
/* A variable's value is not known before the program runs. */
int x;
_Static_assert(x, "x");
