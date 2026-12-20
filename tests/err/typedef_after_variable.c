/* expect: 'T' is declared twice in one scope: the first is on line 3 */
/* A variable and a typedef of one name, in one scope, are still two declarations. */
int T;
typedef int T;
