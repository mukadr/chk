/* expect: 'LAST' undeclared */
enum e { FIRST = LAST, LAST };  /* an enumerator is declared after its value, and so after FIRST */
