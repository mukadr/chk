#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.h"
#include "pp.h"

/*
 * Print the tokens of a file after preprocessing, for chk -E: each line of
 * tokens on a line of its own, with one space between two tokens that had
 * whitespace between them. The spacing of the file is not kept, nor its blank
 * lines, comments and directives.
 */
static void print_tokens(const char *path, const char *src, const char **include_dirs)
{
    struct pp pp;
    struct token t;
    int first = 1;

    pp_init(&pp, path, src, include_dirs);
    for (t = pp_next_token(&pp); t.kind != TOK_EOF; t = pp_next_token(&pp)) {
        if (t.bol && !first)
            printf("\n");
        else if (t.space && !first)
            printf(" ");
        printf("%.*s", t.len, t.start);
        first = 0;
    }
    if (!first)
        printf("\n");
}

static int usage(void)
{
    fprintf(stderr, "usage: chk [--dump-ast | -E] [-I dir]... <file>\n");
    return 1;
}

/*
 * The options come in any order, before or after the file. Each -I names a
 * directory to look for included files in, as -I dir or -Idir.
 */
int main(int argc, char **argv)
{
    const char *path = NULL;
    const char **include_dirs;
    int ndirs = 0;
    int dump = 0;
    int tokens = 0;
    char *src;
    struct node *unit;
    int i;

    include_dirs = malloc(argc * sizeof(*include_dirs));     /* more than enough */
    if (include_dirs == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        return 1;
    }
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dump-ast") == 0 && !tokens)
            dump = 1;
        else if (strcmp(argv[i], "-E") == 0 && !dump)
            tokens = 1;
        else if (strcmp(argv[i], "-I") == 0 && i + 1 < argc)
            include_dirs[ndirs++] = argv[++i];
        else if (strncmp(argv[i], "-I", 2) == 0 && argv[i][2] != '\0')
            include_dirs[ndirs++] = argv[i] + 2;
        else if (argv[i][0] != '-' && path == NULL)
            path = argv[i];
        else
            return usage();
    }
    if (path == NULL)
        return usage();
    include_dirs[ndirs] = NULL;

    src = read_file(path);
    if (src == NULL) {
        perror(path);
        return 1;
    }
    if (tokens) {
        print_tokens(path, src, include_dirs);
        free(src);
        free(include_dirs);
        return 0;
    }
    unit = parse(path, src, include_dirs);
    if (dump)
        dump_ast(unit);
    free(src);
    free(include_dirs);

    return 0;
}
