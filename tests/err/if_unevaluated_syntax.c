/* expect: expected an expression at the end of '#if' */
/* an operand that is not evaluated must still be an expression */
#if 0 &&
#endif
