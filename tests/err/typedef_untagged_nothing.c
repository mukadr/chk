/* expect: a struct with no tag and no declarator declares nothing */
typedef struct { int x; };              /* no tag, so typedef or not, nothing is declared */
