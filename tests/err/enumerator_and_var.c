/* expect: 'RED' is declared twice in one scope: the first is on line 2 */
int RED;
enum color { RED, GREEN };  /* an enumerator has no linkage, though the variable has */
