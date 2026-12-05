/* The conditional operator: below ||, above assignment, and right associative. */
int main(void)
{
    int a;
    int b;
    int c;
    int d;
    int e;
    int x;

    a ? b : c;
    a ? b : c ? d : e;      /* right: a ? b : (c ? d : e) */
    a ? b ? c : d : e;      /* the middle operand can be a conditional too */
    a || b ? c : d;         /* || under ?: */
    x = a ? b : c;          /* ?: under = */
    a ? x = 1 : c;          /* the middle operand is a full expression, so it may assign */
    return a < b ? a : b;
}
