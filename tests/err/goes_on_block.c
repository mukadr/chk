/* expect: expected ';', found 'return' */
/* expect: expected expression, found ')' */
/* expect: expected ';', found 'in_the_body' */
/* expect: expected ';', found 'in_the_else' */
/* expect: expected ';', found 'i' */
/* expect: expected ';', found 'in_the_loop' */
/* expect: expected ')', found ';' */
/* expect: expected '(', found 'a' */
/* expect: expected identifier, found '3' */
/* expect: expected expression, found 'else' */
/* expect: expected a statement, found a declaration */
/* expect: unexpected character '@' */
/* expect: expected '}', found end of file */
/* the same in a block, whose next statement chk goes on at */
int f(int a)
{
    int x = 1
    return x;
    /* the body of an if whose condition has the error is still read, and its else too */
    if (a == ) {
        a in_the_body;
    } else {
        a in_the_else;
    }
    /* a ';' in the header doesn't end the statement, so the body is read */
    for (a = 0 i < 3; i++) {
        a in_the_loop;
    }
    a = (1 + 2;
    a = 2;
    while a { a = 3; }
    { { goto 3; } }
}
int g(int a)
{
    else a = 1;
    if (a)
        int in_no_block;
    a = 1 @ + 2;
    { typedef int only_here; only_here x; }
    a = 2;
