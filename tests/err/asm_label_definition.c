/* options: -std=gnu11 */
/* expect: a function definition can't have an asm label */
/* GCC takes an asm label where a function is declared, not where it is defined. */
int f(void) asm("g")
{
    return 0;
}
