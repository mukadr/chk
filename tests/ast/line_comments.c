// A // comment (C99) runs to the end of the line.
int x;  // after code
        // alone on a line, indented
/* a // inside a block comment is just text */
// a /* inside a line comment opens nothing
char *url = "http://example.com";   // inside a string, // is text

int main(void)
{
    return 6 //* in C89 this was 6 / 2; in C99 the line ends at the // */ 2
        ;
}
