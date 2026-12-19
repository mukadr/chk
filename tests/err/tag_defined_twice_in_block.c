/* expect: 'struct S' is defined twice in one scope: the first body is on line 4 */
void f(void)
{
    struct S { int x; } a;
    struct S { int y; } b;
}
