/* Unary * reads through a pointer, and *p names an object, so it can be assigned to. */
int main(void)
{
    int x;
    int *p;
    int **pp;

    *p = 1;         /* *p is an lvalue */
    x = *p;
    **pp = 2;       /* prefix operators nest: *(*pp) */
    *p++;           /* postfix binds tighter: *(p++), p moves, not what it points to */
    (*p)++;         /* parentheses: what p points to is incremented */
    ++*p;           /* ++(*p) */
    *p += 1;
    x = *p * *p;    /* a binary * between two unary ones */
    x = 2**p;       /* 2 * (*p): a * at the start of an operand is unary */
    return *p;
}
