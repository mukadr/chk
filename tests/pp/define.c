/* #define and #undef make no tokens; macros are kept, not yet expanded. */
#define ONE 1
#define EMPTY
#define SUM a + b
#define SUM a   +   /* the same: as much space, or a comment, is still a space */ b
#define inline      /* a keyword is an identifier to the preprocessor */
int x = ONE;
#undef SUM
#define SUM a+b     /* once forgotten, a name can be defined anew */
#undef NEVER_DEFINED
int y;
