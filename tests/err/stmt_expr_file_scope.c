/* options: -std=gnu11 */
/* expect: a statement expression can only be inside a function */
/* A statement expression runs statements, which only a function's body may hold. */
int x = ({ 1; });
