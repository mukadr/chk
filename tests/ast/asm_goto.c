/* options: -std=gnu11 */
/* asm goto may jump to the labels it lists after the clobbers, each linked to its label as a goto is. */
int x;
void f(void)
{
    asm goto ("jmp %l0" :::: out);
    asm goto ("" : : : "memory" : out, again);  /* clobbers, then two labels */
    asm volatile goto ("" :::: out);            /* the qualifiers in any order */
    asm goto inline ("" :::: out);
    asm goto ("" : "=r"(x) ::: out);            /* outputs too, as GCC 11 takes */
again:
    asm goto ("" :::: later);                   /* a label further on */
out:
    return;
later:
    x = 1;
}
