/* options: -std=gnu11 */
/* expect: 'g' is declared inline, of external linkage, but never defined in the file */
/* Nor does it excuse another function from being defined. */
inline __attribute__((gnu_inline)) int f(void);
inline int g(void);
