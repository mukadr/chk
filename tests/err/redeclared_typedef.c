/* expect: 'T' is declared again as a typedef of another type: the first is on line 2 */
typedef int T;
typedef long T;     /* C11 allows a typedef name again, but only of the same type */
