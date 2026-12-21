/* expect: a macro name must be an identifier, not 'L"x"' */
#define L"x" 1      /* one token, a string: L is no name here */
