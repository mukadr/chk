/* expect: declarations must come before statements in C89 */
int main(void)
{
    int x;
    ;
    int y;
    return 0;
}
