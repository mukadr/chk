/* options: -std=gnu11 */
/* expect: '=' can't change a const object */
/* typeof of an expression keeps its qualifiers. */
const int c = 1;
void f(void)
{
    typeof(c) d = 2;
    d = 3;
}
