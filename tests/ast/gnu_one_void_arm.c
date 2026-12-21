/* options: -std=gnu11 */
/* In GNU C one operand of ?: may be void and the other anything, as GCC has it, and the whole is void: the kernel's nfs_errorf logs with a void call, or else with a statement expression whose value is an int. */
void logfc(const char *fmt);
struct S { int a; } s;
int c;
void f(void)
{
    c ? logfc("e") : ({ 0; });      /* void and int */
    c ? s : (void)0;                /* a struct and void */
    c ? (int *)0 : logfc("p");      /* a pointer and void */
}
