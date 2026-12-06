/* expect: invalid suffix "abc" on integer constant */
/* a number runs into the letters after it: this is not 123 followed by a name abc */
int main(void)
{
    return 123abc;
}
