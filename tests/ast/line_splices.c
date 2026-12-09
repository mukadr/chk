/* A backslash at the end of a line joins it to the next, before anything else is read. */
int long_na\
me;                     /* a name split in two */
unsig\
ned int u;              /* a keyword too */
char *s = "two \
halves";                /* a string: the dump shows it whole */
int n = 12\
34;                     /* a number */
int h = 0\
x1F;                    /* 0x, looked ahead to */
long long ll = 1l\
l;                      /* the second l of ll */
double half = .\
5;                      /* a '.' before a digit */
/\
* a comment opened across a splice, and closed across one *\
/
int f(int, .\
..);                    /* the ... of a parameter list */
int main(void)
{
    n +\
= 1;                    /* an operator: += */
    /\
/ a line comment opened across a splice
    // a line comment that ends in a backslash goes on \
    n = 0;  (still the comment, so this assignment is not in the tree)
    return n;\
\
}
