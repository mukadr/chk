/* expect: 'g' is declared as a function returning an array, which C doesn't allow */
typedef int A[3];
A g(void);
