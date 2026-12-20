/* expect: 'F' is declared again as a typedef of another type: the first is on line 3 */
/* Nor are two prototypes whose parameters have different types. */
typedef int F(int);
typedef int F(long);
