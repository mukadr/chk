/* The type of a character, floating or string constant. */
/* options: --target=x86_64-linux */
void f(void)
{
    'a';                        /* a character constant is an int, not a char */
    'ab';                       /* even one of two characters */
    L'a';                       /* wide: wchar_t, an int on this target */
    1.5;                        /* double */
    1.5f;                       /* float */
    1.5L;                       /* long double */
    0x1p3f;                     /* hexadecimal: its f after the exponent is the suffix */
    0x1.fp3;                    /* and here the f before the p is a digit */
    "abc";                      /* char [4]: the '\0' counts */
    "";                         /* char [1] */
    "\x41\102\t\\";             /* an escape is one character: char [5] */
    "\1234";                    /* an octal escape stops at 3 digits: \123 then 4 */
    "\x0041z";                  /* a hexadecimal one goes on: \x0041 then z */
    "a" "bc";                   /* adjacent strings are one: char [4] */
    "é";                        /* é is 2 bytes of UTF-8: char [3] */
    L"é";                       /* but one wide character: wchar_t [2] */
    "a" L"é";                   /* one wide part makes all of it wide: wchar_t [3] */
    "two \
halves";                        /* a line splice is not in the string */
}
