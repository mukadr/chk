/* expect: 'f' is declared again with another type: the first is on line 2 */
int f();
int f(char c);                  /* a call through () passes a char as an int */
