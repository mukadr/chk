#ifndef ERROR_H
#define ERROR_H

#include <stdarg.h>

/* Print an error at a place in a file, as file:line:col: error: and the message, which fmt and ap make as printf does. */
void report_error(const char *file, int line, int col, const char *fmt, va_list ap);

#endif
