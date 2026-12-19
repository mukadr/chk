/* expect: 'T' is declared twice in one scope: the first is on line 2 */
typedef int T;
typedef int T;      /* C99 allows a typedef name once, even of the same type; C11 relaxed it */
