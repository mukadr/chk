/* expect: 'x' is declared again with another type: the first is on line 3 */
enum E { A = -1 };              /* a negative value: int */
enum E x;
unsigned x;
