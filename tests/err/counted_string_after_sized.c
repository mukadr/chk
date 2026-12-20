/* expect: the initialization of 'c' has a string of 3 characters and a '\0', for an array of 2 */
extern char c[2];
char c[] = "abc";
