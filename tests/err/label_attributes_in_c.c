/* expect: expected ';', found 'f' */
/* In C, __attribute__ is a name, and __attribute__((unused)) a call, with no ';' before f. */
void f(void);
void g(void)
{
out: __attribute__((unused)) f();
}
