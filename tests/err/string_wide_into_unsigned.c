/* expect: the initialization of 'w' gives an array of 'unsigned int' a string of 'int' */
unsigned w[] = L"ab";                   /* wchar_t is int on x86_64 */
