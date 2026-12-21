/* options: --target=x86_64-linux */
#define LETTER 'a'
#if LETTER != 97 || '\n' != 10 || '\141' != LETTER || 'ab' != 0x6162
#error wrong character value
#elif '\xff' != -1 || L'é' != 233
#error wrong signed or wide character value
#endif
int x;
