/* expect: 'T' is declared again as a typedef of another type: the first is on line 3 */
/* Nor is a const int an int. */
typedef int T;
typedef const int T;
