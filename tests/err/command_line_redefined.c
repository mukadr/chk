/* options: -DA=1 -DA=2 */
/* expect: macro 'A' redefined differently */
/* -D follows #define's rules: a macro is defined again only the same way. */
int x;
