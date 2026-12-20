/* options: -std=gnu11 */
/* expect: expected '(', found 'int' */
/* Unlike sizeof, typeof always has parentheses. */
typeof int x;
