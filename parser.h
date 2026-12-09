#ifndef PARSER_H
#define PARSER_H

struct node;

/* Parse a whole file and return its tree. Reports the first error and exits. */
struct node *parse(const char *filename, const char *src);

#endif
