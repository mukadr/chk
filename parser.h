#ifndef PARSER_H
#define PARSER_H

struct node;
struct options;

/*
 * Parse a whole file, as the command line's options ask, and return its tree.
 * Reports the first error and exits.
 */
struct node *parse(const char *filename, const char *src, const struct options *options);

#endif
