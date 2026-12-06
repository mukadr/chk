/* expect: unknown escape sequence: '\8' */
/* 8 is not an octal digit, so \8 is not an octal escape */
int main(void)
{
    char c = '\8';

    return c;
}
