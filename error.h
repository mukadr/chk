#ifndef ERROR_H
#define ERROR_H

#include <stdarg.h>

/*
 * Print an error at a place in a file, as file:line:col: error: and the
 * message, which fmt and ap make as printf does. It returns, for the caller to
 * go on with the file, unless it was the last one that chk is to print: then
 * chk stops.
 */
void report_error(const char *file, int line, int col, const char *fmt, va_list ap);

/* How many errors have been printed so far. */
int error_count(void);

/* Is the last error that was printed on the line numbered line of file? */
int is_error_line(const char *file, int line);

/* Stop after n errors, or never if n is 0. */
void set_max_errors(int n);

#endif
