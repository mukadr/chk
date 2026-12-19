/* wchar_t is unsigned int on aarch64, so a wide constant is too. */
/* options: --target=aarch64-linux */
void f(void)
{
    L'a';
    L"ab";
}
