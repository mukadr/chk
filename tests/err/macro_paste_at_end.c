/* expect: '##' can't be at either end of a macro body */
#define CAT(a, b) a ## b ##
