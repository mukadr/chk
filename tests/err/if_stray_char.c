/* expect: expected an operator in '#if', found '@' */
/* In #if, such a character is no operator. */
#if 1 @ 2
#endif
