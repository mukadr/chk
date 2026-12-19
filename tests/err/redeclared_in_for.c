/* expect: 'i' is declared twice in one scope: the first is on line 4 */
void f(void)
{
    for (int i = 0, i = 1; ; )
        break;
}
