/* expect: tag 'T' is declared as 'struct' on line 2, not 'union' */
struct T;

void f(void)
{
    union T *u;                 /* the T in scope is the file's struct */
}
