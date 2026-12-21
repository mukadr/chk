/* expect: the value of enumerator 'E' must be an integer constant expression */
/* In C a cast in an integer constant expression is of a number to an integer only. */
enum { E = (unsigned long)(void *)4 };
