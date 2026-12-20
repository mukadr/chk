/* expect: 'A' is declared again as a typedef of another type: the first is on line 3 */
/* Two arrays of different sizes are not the same type. */
typedef int A[3];
typedef int A[4];
