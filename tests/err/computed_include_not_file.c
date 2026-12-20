/* expect: expected "file" or <file> after '#include', found 'nothing' */
/* Expanded, the line must be a file name: an identifier left over isn't one. */
#include nothing
