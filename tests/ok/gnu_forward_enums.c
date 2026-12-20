/* options: -std=gnu11 */
/* In GNU C an enum may be named before its enumerators, as GCC has it: an incomplete type, as a struct before its body, which the kernel declares functions with. */
enum E;
enum E get(const void *p);              /* the kernel's get_pfnblock_migratetype */
void set(enum E *e);
enum E *last;
enum E { A, B };
enum E get(const void *p)               /* complete by its definition */
{
    return p ? A : B;
}
void use(void)
{
    enum F *f = 0;                      /* a pointer needs no enumerators */
    (void) f;
}
