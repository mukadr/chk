#ifndef PARSER_H
#define PARSER_H

struct node;
struct target;

/*
 * Parse a whole file, for the given target, and return its tree. Reports the
 * first error and exits. include_dirs are the directories of -I options, in
 * order, then a NULL.
 */
struct node *parse(const char *filename, const char *src, const char **include_dirs, const struct target *target);

#endif
