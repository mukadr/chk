/* options: -std=gnu11 */
/* expect: expected '(', found 'x' */
/* After a '*' as anywhere, __attribute__ takes two pairs of parentheses. */
int * __attribute__ x;
