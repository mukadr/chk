/* expect: 'x' is declared again with another type: the first is on line 3 */
enum E { A };                   /* no negative value: unsigned int */
enum E x;
int x;
