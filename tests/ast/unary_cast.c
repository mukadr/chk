/* The operand of a prefix operator other than ++ and -- is a cast-expression, so it may be a cast. */
int main(void)
{
    int x;
    char *p;

    x = -(int) x;
    x = !(char) x;
    x = ~(long) x * 2;          /* the cast is inside the ~, the * outside both: (~((long) x)) * 2 */
    x = *(int *) p;             /* a dereference of the cast pointer */
    return +(int) -(char) x;    /* prefix operators and casts alternate, right to left */
}
