#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"

static int count;
static const char *last_file;
static int last_line;
static int max_errors = 20;     /* as many as Clang prints */

void report_error(const char *file, int line, int col, const char *fmt, va_list ap)
{
    fprintf(stderr, "%s:%d:%d: error: ", file, line, col);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    last_file = file;
    last_line = line;
    count++;
    if (count == max_errors) {
        if (max_errors > 1)
            fprintf(stderr, "chk: stopped after %d errors: see -fmax-errors\n", count);
        exit(1);
    }
}

int error_count(void)
{
    return count;
}

int is_error_line(const char *file, int line)
{
    return count > 0 && line == last_line && strcmp(file, last_file) == 0;
}

void set_max_errors(int n)
{
    max_errors = n;
}
