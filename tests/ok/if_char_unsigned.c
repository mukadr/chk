/* options: --target=aarch64-linux */
#if '\xff' != 255
#error plain char is unsigned
#endif
/* An unsigned wchar_t converts -1 to unsigned in the comparison. */
#if -1 < L'a'
#error wchar_t is unsigned
#endif
int x;
