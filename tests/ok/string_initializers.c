/* An array of character type takes "...", one of wchar_t's type L"...", and a string may fill its array exactly. */
struct S { char name[4]; int n; };

char exact[3] = "abc";                  /* no room for the '\0', which is left out */
char roomy[8] = "abc";
signed char sc[] = "ab";
unsigned char uc[] = { "ab" };          /* braces around the string */
const char cc[] = "ab" "cd";
int wide[] = L"ab";                     /* wchar_t is int on x86_64 */
int wide_exact[2] = L"ab";
char table[2][4] = { "abc", "de" };
struct S s = { "abcd", 1 };
char *pointers[] = { "a", "b" };        /* pointers, not arrays: no string fills them */
