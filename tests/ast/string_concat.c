/* Adjacent string literals are one string; the dump keeps each piece. */
int puts();

int main(void)
{
    puts("hello");              /* one literal stays a plain string */
    puts("hello, " "world");
    puts("a" "b" "c");          /* any number of pieces */
    puts("one"
         "two");                /* the newline between them is only whitespace */
    puts("a" /* hi */ "b");     /* and so is a comment */
    puts("\x4" "1");            /* escapes are read first: \x4 then 1, not \x41 */
    "x" "y";
    return 0;
}
