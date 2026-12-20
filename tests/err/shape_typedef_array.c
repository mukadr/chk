/* expect: 'arr' is declared as an array of functions, which C doesn't allow */
typedef int F(void);
F arr[2];
