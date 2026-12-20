/* expect: expected ',', found ')' */
/* C11 wants the message; C23 and GNU C may leave it out, but chk doesn't. */
_Static_assert(1);
