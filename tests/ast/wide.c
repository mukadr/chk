/* L'x' and L"..." are wide literals: the L is part of the token. */
int c = L'x';
int n = L'\n';
void *s = L"wide";              /* an array of wchar_t, which a void * takes */
void *t = "narrow" L"wide";     /* C99: if any piece is wide, the string is */
int L = 1;
int l = L + 'x';                /* L with no quote right after it is a name */
