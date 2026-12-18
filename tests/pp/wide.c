/* Wide literals are single tokens to the preprocessor too. */
#define WIDE(s) L ## s          /* pasting L to a string makes a wide string */
#define STR(x) #x
wchar_t *w = WIDE("pasted");
char *s = STR(L"a\n");          /* # keeps the L, and escapes the rest */
