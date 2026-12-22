#ifndef PARSER_H
#define PARSER_H

struct node;
struct options;

/*
 * Parse a whole file, as the command line's options ask, and return its tree.
 * After an error it goes on, to report the others: if error_count() isn't 0,
 * the tree lacks what they were in.
 */
struct node *parse(const char *filename, const char *src, const struct options *options);

#endif
