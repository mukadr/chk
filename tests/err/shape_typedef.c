/* expect: 'T' is declared as an array of functions, which C doesn't allow */
typedef int T[2](void);
