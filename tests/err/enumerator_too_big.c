/* expect: the value of enumerator 'A', 2147483648, is not one an int has */
enum { A = 2147483648 };            /* a long: C99 wants an int */
