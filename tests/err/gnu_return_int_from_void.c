/* options: -std=gnu11 */
/* expect: 'return' with a value, in 'f', which returns void */
/* Only a value of type void may be returned from a function returning void. */
void f(void)
{
    return 1;
}
