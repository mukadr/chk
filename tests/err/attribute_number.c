/* options: -std=gnu11 */
/* expect: expected the name of an attribute, found '1' */
/* An attribute is a word: a name, or a keyword such as const. */
__attribute__((1)) int x;
