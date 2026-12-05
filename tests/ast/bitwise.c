/* The three bitwise levels, between equality and &&: & binds tightest, then ^, then |. */
int main(void)
{
    int a;
    int b;
    int c;

    a & b ^ c;          /* & under ^ */
    a ^ b & c;          /* the same, written the other way round */
    a | b ^ c;          /* ^ under | */
    a & b == c;         /* a classic surprise: == binds tighter, so this is a & (b == c) */
    a | b && b | c;     /* | under && */
    a & b & c;          /* left: (a & b) & c */
    a && b & c;         /* & and && are different tokens: the scanner takes && whole */
    return ~a | b;
}
