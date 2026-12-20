/* expect: '_Generic' has no association of its controlling expression's type, nor a default */
/* The value of a const int is an int: const int is never selected. */
const int ci;
int x = _Generic(ci, const int: 1);
