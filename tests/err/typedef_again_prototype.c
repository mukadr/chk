/* expect: 'F' is declared again as a typedef of another type: the first is on line 3 */
/* A function type with a prototype is not the same as one without. */
typedef int F();
typedef int F(int);
