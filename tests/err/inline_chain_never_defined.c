/* expect: 'g' is declared inline, of external linkage, but never defined in the file */
/* Declared three times, with others between, and defined in none of them. */
inline int g(void);
int unrelated(void);
int g(void);
int another;
extern int g(void);
