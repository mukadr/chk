/* options: -std=gnu11 */
/* In GNU C, a void * and a pointer to a function convert to each other, as GCC has it, so the kernel's initcall_from_entry can return a void * as a function pointer. */
typedef int (*initcall_t)(void);
void *offset_to_ptr(const int *off);
initcall_t from_entry(int *entry)
{
    return offset_to_ptr(entry);        /* return */
}
void take(void *p);
void g(void)
{
    initcall_t fp = offset_to_ptr(0);   /* initialization */
    void *v = fp;                       /* and back */
    v = g;                              /* assignment, of a function's address */
    take(fp);                           /* argument */
    if (v == fp)                        /* comparison */
        return;
    v = 1 ? v : fp;                     /* ?: gives a void * */
}
