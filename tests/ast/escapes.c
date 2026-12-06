/* Octal and hex escapes. Whether a value fits in a char is checked later, not by the scanner. */
int main(void)
{
    char c;

    c = '\0';       /* the null character is an octal escape */
    c = '\7';
    c = '\12';
    c = '\101';     /* at most three octal digits ... */
    c = '\0123';    /* ... so this is \012 followed by 3: two characters */
    c = '\x41';
    c = '\xfF';     /* hex digits in either case */
    c = '\x00041';  /* a hex escape takes every hex digit that follows */
    c = '\x4g';     /* it ends at the first non-hex character: \x4 then g */
    return c == '\0';
}
