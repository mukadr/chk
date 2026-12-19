/* expect: 'p' is declared again with another type: the first is on line 2 */
int *p;
const int *p;                   /* what a pointer points to must agree, qualifiers too */
