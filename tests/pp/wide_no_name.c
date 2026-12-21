/* L"x" and L'x' are each one token, whose L is not the macro L. */
#define L wrong
#define id(x) x
L"a" L'b' id(L"c") L
