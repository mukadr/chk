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
static void print_tokens(const char *path, const char *src)
{
    struct pp pp;
    struct token t;
    int first = 1;

    pp_init(&pp, path, src);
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

int main(int argc, char **argv)
{
    const char *path;
    int dump = 0;
    int tokens = 0;
    char *src;
    struct node *unit;

    if (argc == 3 && strcmp(argv[1], "--dump-ast") == 0) {
        dump = 1;
        path = argv[2];
    } else if (argc == 3 && strcmp(argv[1], "-E") == 0) {
        tokens = 1;
        path = argv[2];
    } else if (argc == 2) {
        path = argv[1];
    } else {
        fprintf(stderr, "usage: chk [--dump-ast | -E] <file>\n");
        return 1;
    }

    src = read_file(path);
    if (src == NULL) {
        perror(path);
        return 1;
    }
    if (tokens) {
        print_tokens(path, src);
        free(src);
        return 0;
    }
    unit = parse(path, src);
    if (dump)
        dump_ast(unit);
    free(src);

    return 0;
}
