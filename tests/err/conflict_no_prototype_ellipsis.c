/* expect: 'f' is declared again with another type: the first is on line 2 */
int f();
int f(int n, ...);              /* () can't declare a function with ... */
