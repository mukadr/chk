/* expect: the initialization of 't' has a string of 4 characters and a '\0', for an array of 3 */
char t[2][3] = { "abc", "abcd" };       /* the first fits exactly, the second doesn't */
