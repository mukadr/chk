/* C11's _Static_assert is a declaration that declares nothing: it may stand at file scope, among a struct's members, in a block, and in a for header. */
_Static_assert(1, "at file scope");
struct S {
    int a;
    _Static_assert(sizeof(int) == 4, "among" " members");
    char b;
};
void f(void)
{
    _Static_assert('a' != 0, L"in a block");
    for (_Static_assert(2, "in a for header"); ;)
        break;
}
