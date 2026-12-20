/* expect: 'a' is declared as an array of arrays of unknown size, which C doesn't allow */
typedef int T[];
extern T a[2];
