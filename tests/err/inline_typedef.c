/* expect: 'T' is declared inline, which only a function can be */
typedef inline int T;                   /* the parser keeps inline on a typedef, for this */
