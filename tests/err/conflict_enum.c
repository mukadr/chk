/* expect: 'e' is declared again with another type: the first is on line 3 */
enum E { A };
enum E e;
long e;                         /* an enum is int or unsigned int, never long */
