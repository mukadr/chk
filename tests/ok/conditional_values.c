/* ?: in a constant expression is the operand it takes, converted to its type. */
int g(long x)
{
    switch (x) {
    case 1 ? -1 : 0u:           /* 4294967295: unsigned int is the type, so -1 becomes that */
    case -1:                    /* which is no -1 in a long */
        break;
    case 0 ? 1 / 0 : 7:         /* the arm not taken is never evaluated */
        break;
    }
    return 0;
}
