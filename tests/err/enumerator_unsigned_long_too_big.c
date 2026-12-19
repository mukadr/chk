/* expect: the value of enumerator 'A', 18446744073709551615, is not one an int has */
enum { A = 18446744073709551615ul };    /* its low bits are -1's, but it is no -1 */
