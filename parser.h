#ifndef PARSER_H
#define PARSER_H

struct node;

/*
 * Parse a whole file and return its tree. Reports the first error and exits.
 * include_dirs are the directories of -I options, in order, then a NULL.
 */
struct node *parse(const char *filename, const char *src, const char **include_dirs);

#endif
