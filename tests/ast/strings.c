/* String literals are dumped as written, quotes and escapes included. */
int puts();     /* no parameter list, so any argument is accepted: char * comes with pointers */

int main(void)
{
    puts("hello, world\n");
    puts("");                       /* unlike '', an empty string is fine */
    puts("it's");                   /* a single quote needs no escape in a string */
    puts("say \"hi\"");             /* an escaped quote does not end the string */
    puts("\x41\102\t\\");           /* the same escapes as character constants */
    puts("/* not a comment */");    /* inside a string, this is just text */
    "unused";                       /* an expression statement can be a bare string */
    return 0;
}
