/* GCC's __extension__ asks it not to warn about what follows. chk warns about nothing, and drops it. */
__extension__ typedef long long int64;  /* before an external declaration */
__extension__ __extension__ int twice;  /* more than one will do */
struct S {
    __extension__ long long big;        /* before a member */
};
int f(void)
{
    __extension__ int local = 1;        /* before a declaration in a block */
    __extension__ local = 2;            /* and before an expression statement */
    return __extension__ local + 1;     /* before an operand: the + is outside it */
}
