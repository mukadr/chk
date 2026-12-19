/* expect: 'f' is declared again with another type: the first is on line 2 */
int f(int (*p)[3]);
int f(int (*p)[4]);             /* a pointer to an array of 4 is no pointer to an array of 3 */
