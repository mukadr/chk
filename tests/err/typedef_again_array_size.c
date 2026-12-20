/* expect: 'A' is declared again as a typedef of another type: the first is on line 3 */
/* int [] and int [3] are compatible, but not the same type. */
typedef int A[];
typedef int A[3];
