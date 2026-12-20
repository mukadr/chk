/* options: -std=gnu11 */
/* GNU C's labels as values: &&name is a void * to a label of the function, linked as a goto is, and an address constant; goto *p jumps where p points. */
int run(int op)
{
    static const void *const table[] = { &&add, &&sub, [2 ... 3] = &&done };     /* the kernel's jump tables */
    void *p = &&done;
    int *ip = &&done;                   /* a void * converts to any object pointer */
    int acc = 0;

    goto *table[op];
add:
    acc++;
    goto *p;
sub:
    acc--;
    goto *(op ? ip : p);                /* any pointer */
done:
    return acc;
}

void local(void)
{
    __label__ out;                      /* a local label's address too */
    void *q = &&out;
    goto *q;
out:
    ;
}
