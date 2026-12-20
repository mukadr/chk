/* options: -std=gnu11 */
/* expect: a function definition has its attributes before its declarator, not after it */
/* GCC takes a function's attributes after its declarator only where it is declared, not defined. */
void f(void) __attribute__((cold))
{
}
