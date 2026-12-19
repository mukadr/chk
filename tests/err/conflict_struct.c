/* expect: 'f' is declared again with another type: the first is on line 3 */
/* with no S in scope, each parameter list declares an S of its own: two tags, two types */
int f(struct S *p);
int f(struct S *p);
