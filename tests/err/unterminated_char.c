/* expect: missing terminating ' character */
/* a character constant cannot span lines */
int main(void)
{
    char c = 'a;

    return c;
}
