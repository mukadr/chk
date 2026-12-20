/* options: -std=gnu11 */
/* GNU C: asm ("y") after a declarator gives the name the assembler knows it by, before its attributes; with one, register may stand at file scope, for a global register variable. */
register unsigned long sp asm("rsp");
extern int f(void) __asm__("g");
int x asm("y") __attribute__((unused)) = 1, z __asm("w" "v");
typedef int T asm("t"), U asm("u");
void k(void)
{
    static int s asm("s1");
    register int r asm("rbx");
    extern int e asm("e1");
}
