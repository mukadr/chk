/* options: -std=gnu11 */
/* expect: a case value must be an integer constant expression */
/* An object's address is known only when the program is linked. */
int g;
int f(unsigned long v)
{
    switch (v) {
    case (unsigned long)&g:
        return 1;
    }
    return 0;
}
