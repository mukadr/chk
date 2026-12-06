/* expect: missing terminating " character */
/* a string literal cannot span lines */
int puts();

int main(void)
{
    puts("hello);
    return 0;
}
