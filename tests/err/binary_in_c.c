/* expect: invalid suffix "b101" on integer constant */
/* Binary constants are GNU C's: in C, 0 is the constant and b101 a suffix. */
int a = 0b101;
