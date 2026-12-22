#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "ast.h"
#include "chk.h"
#include "error.h"
#include "options.h"
#include "parser.h"
#include "pp.h"
#include "sema.h"
#include "target.h"

/*
 * Print the tokens of a file after preprocessing, for chk -E: each line of
 * tokens on a line of its own, with one space between two tokens that had
 * whitespace between them. The spacing of the file is not kept, nor its blank
 * lines, comments and directives.
 */
static void print_tokens(const char *path, const char *src, const struct options *options)
{
    struct pp pp;
    struct token t;
    int first = 1;

    pp_init(&pp, path, src, options);
    for (pp_next_token(&pp, &t); t.kind != TOK_EOF; pp_next_token(&pp, &t)) {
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

/* The number that text is in decimal, with nothing after it, or -1 if it isn't one or is too big. */
static int read_number(const char *text)
{
    char *end;
    long n;

    if (text[0] < '0' || text[0] > '9')
        return -1;
    n = strtol(text, &end, 10);
    return *end == '\0' && n <= 1000000000L ? (int)n : -1;
}

/*
 * Read the standard s of a -std= option into options: 1 if chk knows it, 0 if
 * not. A gnu one is GNU C; the years are those GCC knows.
 */
static int read_standard(const char *s, struct options *options)
{
    static const char *const years[] = { "89", "90", "99", "11", "17", "18", "23" };
    size_t i;

    if (strncmp(s, "gnu", 3) == 0) {
        options->gnu = 1;
        s += 3;
    } else if (s[0] == 'c') {
        s++;
    } else {
        return 0;
    }
    for (i = 0; i < ARRAY_SIZE(years); i++) {
        if (strcmp(s, years[i]) == 0)
            return 1;
    }
    return 0;
}

static int usage(void)
{
    fprintf(stderr, "usage: chk [--dump-ast | -E] [--parse-only] [--target=NAME] [-I dir]... [-D name[=value]]...\n"
        "           [-U name]... [-include file]... [-nostdinc] [-ffreestanding]\n"
        "           [-std=STD] [-funsigned-char | -fsigned-char] [-fshort-wchar] [-fms-extensions]\n"
        "           [-fmax-errors=N] <file>\n");
    return 1;
}

/*
 * The options come in any order, before or after the file. Each -I names a
 * directory to look for included files in, as -I dir or -Idir. --target names
 * the machine the program is for, from those in target.c; without it, chk
 * takes the machine it was built on. -D name, -D name=value and -U name define
 * and undefine macros as GCC's do, in order, after the predefined ones; each
 * may be written with no space, -Dname. -include file reads the file first, as
 * if it were #include'd at the top. -nostdinc, which tells GCC not to look in
 * the system's directories, changes nothing: chk only looks in the -I ones.
 * -ffreestanding makes __STDC_HOSTED__ 0, for a program with no C library.
 * -std= names a standard, as GCC's does: c89 to c23 change nothing, as chk
 * accepts one language, and gnu89 to gnu23 turn on GNU C, GCC's dialect.
 * -funsigned-char and -fsigned-char make plain char unsigned or signed, and
 * -fshort-wchar makes wchar_t an unsigned short, whatever the target says, as
 * GCC's do: they change a copy of the target. -fms-extensions lets a struct or
 * union named by its tag or a typedef be an anonymous member. -fmax-errors=
 * is how many errors chk prints before it stops, or 0 for all of them.
 * --parse-only stops after the parser: the
 * semantic phase doesn't run, and --dump-ast prints the tree with no types. -E
 * stops before the parser, so the two don't go together.
 */
int main(int argc, char **argv)
{
    const char *path = NULL;
    const char **include_dirs;
    const char **macros;
    const char **forced;
    char *macro;
    const char *target_name = NULL;
    struct options options = { 0 };     /* the rest is set once the options are read */
    int ndirs = 0;
    int nmacros = 0;
    int nforced = 0;
    int dump = 0;
    int tokens = 0;
    int parse_only = 0;
    int char_signed = -1;           /* -fsigned-char 1, -funsigned-char 0, neither -1 */
    int short_wchar = 0;
    struct target custom;
    char *src;
    struct node *unit;
    int i;

    include_dirs = malloc(argc * sizeof(*include_dirs));     /* more than enough */
    macros = malloc(argc * sizeof(*macros));
    forced = malloc(argc * sizeof(*forced));
    if (include_dirs == NULL || macros == NULL || forced == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        return 1;
    }
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dump-ast") == 0 && !tokens)
            dump = 1;
        else if (strcmp(argv[i], "-E") == 0 && !dump && !parse_only)
            tokens = 1;
        else if (strcmp(argv[i], "--parse-only") == 0 && !tokens)
            parse_only = 1;
        else if (strcmp(argv[i], "-I") == 0 && i + 1 < argc)
            include_dirs[ndirs++] = argv[++i];
        else if (strncmp(argv[i], "-I", 2) == 0 && argv[i][2] != '\0')
            include_dirs[ndirs++] = argv[i] + 2;
        else if ((strcmp(argv[i], "-D") == 0 || strcmp(argv[i], "-U") == 0) && i + 1 < argc) {
            macro = alloc(strlen(argv[i + 1]) + 2);     /* -D name: kept as Dname, as -Dname is */
            macro[0] = argv[i][1];
            strcpy(macro + 1, argv[++i]);
            macros[nmacros++] = macro;
        } else if ((strncmp(argv[i], "-D", 2) == 0 || strncmp(argv[i], "-U", 2) == 0) && argv[i][2] != '\0')
            macros[nmacros++] = argv[i] + 1;
        else if (strcmp(argv[i], "-nostdinc") == 0)
            ;
        else if (strcmp(argv[i], "-ffreestanding") == 0)
            options.freestanding = 1;
        else if (strcmp(argv[i], "-funsigned-char") == 0 || strcmp(argv[i], "-fsigned-char") == 0)
            char_signed = argv[i][2] == 's';
        else if (strcmp(argv[i], "-fshort-wchar") == 0)
            short_wchar = 1;
        else if (strcmp(argv[i], "-fms-extensions") == 0)
            options.ms = 1;
        else if (strncmp(argv[i], "-fmax-errors=", 13) == 0 && read_number(argv[i] + 13) >= 0)
            set_max_errors(read_number(argv[i] + 13));
        else if (strncmp(argv[i], "-std=", 5) == 0) {
            if (!read_standard(argv[i] + 5, &options)) {
                fprintf(stderr, "chk: unknown standard '%s'\n", argv[i] + 5);
                return 1;
            }
        }
        else if (strcmp(argv[i], "-include") == 0 && i + 1 < argc)
            forced[nforced++] = argv[++i];
        else if (strncmp(argv[i], "--target=", 9) == 0 && target_name == NULL)
            target_name = argv[i] + 9;
        else if (argv[i][0] != '-' && path == NULL)
            path = argv[i];
        else
            return usage();
    }
    if (path == NULL)
        return usage();
    include_dirs[ndirs] = NULL;
    macros[nmacros] = NULL;
    forced[nforced] = NULL;
    options.include_dirs = include_dirs;
    options.macros = macros;
    options.forced = forced;
    if (target_name != NULL) {
        options.target = find_target(target_name);
        if (options.target == NULL) {
            fprintf(stderr, "chk: unknown target '%s'\n", target_name);
            return 1;
        }
    } else {
        options.target = default_target();
        if (options.target == NULL) {
            fprintf(stderr, "chk: no target for this machine: give one with --target\n");
            return 1;
        }
    }
    custom = *options.target;
    if (char_signed != -1)
        custom.char_signed = char_signed;
    if (short_wchar)
        custom.wchar_type = TY_USHORT;
    options.target = &custom;

    src = read_file(path);
    if (src == NULL) {
        perror(path);
        return 1;
    }
    if (tokens) {
        print_tokens(path, src, &options);
        free(src);
        free(include_dirs);
        free(macros);
        free(forced);
        return error_count() > 0;
    }
    unit = parse(path, src, &options);
    if (error_count() > 0)
        return 1;       /* the tree may lack what an error was in, so it isn't checked */
    if (!parse_only)
        check(unit, &options);
    if (error_count() > 0)
        return 1;
    if (dump)
        dump_ast(unit);
    free(src);
    free(include_dirs);
    free(macros);
    free(forced);

    return 0;
}
