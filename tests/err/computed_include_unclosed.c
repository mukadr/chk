/* expect: expected "file" or <file> after '#include', found '<' */
/* A < must end at a >, the last token of the line. */
#define OPEN <angle.h
#include OPEN
