#include <stdio.h>
#include "error.h"

void report_error(const char *file, int line, int col, const char *fmt, va_list ap)
{
    fprintf(stderr, "%s:%d:%d: error: ", file, line, col);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
}
