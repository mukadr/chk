/* expect: 'f' is declared inline, of external linkage, but never defined in the file */
int f(void);
inline int f(void);                     /* inline later, and still no definition */
