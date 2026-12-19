/* expect: 'f' is declared again with another type: the first is on line 2 */
int f(void (*g)(int));
int f(void (*g)(long));         /* a parameter's own parameters are compared too */
