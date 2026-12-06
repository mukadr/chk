/* Character constants are dumped as written, quotes and escapes included. */
int main(void)
{
    char c;

    c = 'a';
    c = ' ';
    c = '"';        /* a double quote needs no escape between single quotes */
    c = '\n';
    c = '\t';
    c = '\v';
    c = '\b';
    c = '\r';
    c = '\f';
    c = '\a';
    c = '\\';       /* the escape for the backslash itself */
    c = '\'';       /* the quote does not end the constant */
    c = '\"';       /* allowed, though not needed */
    c = '\?';       /* exists so that ?? need not start a trigraph */
    c = 'ab';       /* several characters: valid syntax, implementation-defined value */
    return c == 'z' + 1;
}
