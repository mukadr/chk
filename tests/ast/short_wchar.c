/* options: --target=x86_64-linux -fshort-wchar */
/* -fshort-wchar: a wide string is an array of unsigned short, and a wide character one too. */
void f(void)
{
    L"ab";
    L'x';
}
