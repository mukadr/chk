/* expect: the value of enumerator 'E' must be an integer constant expression */
/* In C a comparison of pointers is no integer constant expression. */
enum { E = (int *)0 == (int *)0 };
