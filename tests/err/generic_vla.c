/* expect: a '_Generic' association can't have a variably modified type */
/* Nor one whose size is known only as the program runs. */
void g(int n) { int x = _Generic(n, int (*)[n]: 1, default: 2); }
