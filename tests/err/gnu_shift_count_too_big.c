/* options: -std=gnu11 */
/* expect: a shift by a count that is negative or not below the width of 'int' */
/* A count not below the width is still no constant. */
enum { A = 1 << 32 };
