#ifndef PARSER_H
#define PARSER_H

struct node;

/*
 * Parse a whole file and return its tree. Reports the first error and exits.
 * src is changed in place (see scanner_init) and must outlive the tree.
 */
struct node *parse(const char *filename, char *src);

#endif
