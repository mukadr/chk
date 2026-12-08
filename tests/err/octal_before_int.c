/* expect: invalid digit '8' in octal constant */
/* the check waits for the end of the digits, but with no '.' after them 0189 is still octal */
int main(void)
{
    return 0189 + 1;
}
