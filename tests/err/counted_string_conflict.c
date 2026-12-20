/* expect: 's' is declared again with another type: the first is on line 2 */
char s[] = "abc";                       /* a char [4] */
extern char s[3];
