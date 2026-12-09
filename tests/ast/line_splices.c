/* A backslash at the end of a line joins it to the next, before anything else is read. */
int long_na\
me;                     /* a name split in two */
unsig\
ned int u;              /* a keyword too */
char *s = "two \
halves";                /* a string: the dump shows it whole */
int n = 12\
34;                     /* a number */
int main(void)
{
    n +\
= 1;                    /* an operator: += */
    // a line comment that ends in a backslash goes on \
    n = 0;  (still the comment, so this assignment is not in the tree)
    return n;\
\
}
