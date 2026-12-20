/* options: -std=gnu11 */
/* expect: expected '(', found 'packed' */
/* The attributes go in two pairs of parentheses. */
__attribute__(packed) int x;
