/* char works wherever int does: variables, parameters, return types. */
char c;
int chars;      /* starts like the keyword, but is an identifier */
int cha;        /* a prefix of the keyword is an identifier too */

char upper(char ch, int);

char upper(char ch, int shift)
{
    char result = ch - shift;

    return result;
}
