/* expect: invalid digit '8' in octal constant */
/* a leading 0 makes this octal, and octal has no 8 */
int main(void)
{
    return 08;
}
