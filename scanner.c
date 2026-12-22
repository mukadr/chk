#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "chk.h"
#include "error.h"
#include "names.h"
#include "scanner.h"


/*
 * A backslash at the end of a line joins it to the next (C99 5.1.1.2,
 * translation phase 2), before anything else is read, so a line may be split
 * anywhere, even inside a name or a string. The scanner does it as it goes:
 * next_char and peek_char step over each splice, and a token with
 * one inside gets a clean copy of its text (see next_token).
 *
 * Is p a backslash that ends a line? Returns the length of the backslash and
 * its newline, or 0.
 */
static int splice_length(const char *p)
{
    if (p[0] != '\\')
        return 0;
    if (p[1] == '\n')
        return 2;
    if (p[1] == '\r' && p[2] == '\n')
        return 3;
    return 0;
}

/*
 * Step over the splices at s->cur, counting their lines: the text goes on at
 * the start of the next line as written.
 */
static void skip_splices(struct scanner *s)
{
    int n;

    while ((n = splice_length(s->cur)) > 0) {
        s->cur += n;
        s->line++;
        s->col = 1;
        s->spliced = 1;
    }
}

/*
 * Scan src, the text of the file filename. It must last as long as the
 * tokens: their text points into it, but for a token with a splice inside.
 */
void scanner_init(struct scanner *s, const char *filename, const char *src)
{
    s->filename = filename;
    s->cur = src;
    s->line = 1;
    s->col = 1;
    s->at_start = 1;
    s->spliced = 0;
    s->origin = NULL;
    s->gnu = 0;
    skip_splices(s);
}

/*
 * Report an error at the given position. The caller goes on, and makes what
 * token it can of the text. A position in text that the
 * preprocessor made is in no file: the error is reported at s->origin instead.
 */
static void scan_error(struct scanner *s, int line, int col, const char *fmt, ...)
{
    va_list ap;

    if (s->origin != NULL) {
        line = s->origin->line;
        col = s->origin->col;
    }
    va_start(ap, fmt);
    report_error(s->filename, line, col, fmt, ap);
    va_end(ap);
}

/* Consume one character, keeping line and column up to date. */
static void next_char(struct scanner *s)
{
    if (*s->cur == '\n') {
        s->line++;
        s->col = 1;
    } else {
        s->col++;
    }
    s->cur++;
    skip_splices(s);
}

/*
 * Consume the characters from s->cur up to end at once, as next_char would
 * one by one: there must be no newline among them, nor a backslash, which
 * might start a splice, so only the column moves. The hot loops of the scanner
 * find such a run, of a name's letters, of blanks or of a comment's text, and
 * leave the rest to next_char.
 */
static void advance_run(struct scanner *s, const char *end)
{
    s->col += (int)(end - s->cur);
    s->cur = end;
    skip_splices(s);
}

/*
 * The character n places after the current one, splices skipped: what
 * s->cur[n] would be in the spliced text. s->cur itself is never at a splice,
 * since next_char steps over them.
 */
static char peek_char(const struct scanner *s, int n)
{
    const char *p = s->cur;

    while (n > 0 && *p != '\0') {
        p++;
        while (splice_length(p) > 0)
            p += splice_length(p);
        n--;
    }
    return *p;
}

/* Skip a comment. s->cur points at the opening slash. */
static void skip_comment(struct scanner *s)
{
    int line = s->line;
    int col = s->col;

    const char *end;

    next_char(s);   /* '/' */
    next_char(s);   /* '*' */
    while (!(*s->cur == '*' && peek_char(s, 1) == '/')) {
        if (*s->cur == '\0') {
            scan_error(s, line, col, "unterminated comment");
            exit(1);    /* it took the rest of the file */
        }
        for (end = s->cur; *end != '*' && *end != '\n' && *end != '\\' && *end != '\0'; end++)
            ;
        if (end > s->cur)
            advance_run(s, end);
        else
            next_char(s);
    }
    next_char(s);   /* '*' */
    next_char(s);   /* '/' */
}

/*
 * Skip a // comment (C99): everything up to the end of the line. s->cur points
 * at the first slash. The newline is left for skip_whitespace, and a comment on
 * the last line may end at the end of the input instead.
 */
static void skip_line_comment(struct scanner *s)
{
    const char *end;

    while (*s->cur != '\n' && *s->cur != '\0') {
        for (end = s->cur; *end != '\n' && *end != '\\' && *end != '\0'; end++)
            ;
        if (end > s->cur)
            advance_run(s, end);
        else
            next_char(s);
    }
}

/*
 * Skip the whitespace before a token, and note in t what was skipped: t->bol
 * if a newline was, t->space if anything was. Comments are whitespace too: the
 * standard replaces each with one space, so a newline inside a comment doesn't
 * start a line. The preprocessor needs both flags: a directive is a '#' that
 * starts a line, and #define f(x) differs from #define f (x).
 */
static void skip_whitespace(struct scanner *s, struct token *t)
{
    const char *end;

    for (;;) {
        switch (*s->cur) {
        case ' ':
        case '\t':
            for (end = s->cur; *end == ' ' || *end == '\t'; end++)
                ;
            advance_run(s, end);
            break;
        case '\n':
            t->bol = 1;
            /* fall through */
        case '\r':
        case '\v':
        case '\f':
            next_char(s);
            break;
        case '/':
            if (peek_char(s, 1) == '*')
                skip_comment(s);
            else if (peek_char(s, 1) == '/')
                skip_line_comment(s);
            else
                return;
            break;
        default:
            return;
        }
        t->space = 1;
    }
}

/*
 * Does the line, or the file, end before the next token? Directives end where
 * their line does. This looks ahead on a copy of the scanner, and only at
 * whitespace: the next token isn't scanned, so nothing in it can be an error yet.
 */
int at_line_end(const struct scanner *s)
{
    struct scanner ahead = *s;
    struct token t;

    t.bol = 0;
    skip_whitespace(&ahead, &t);
    return t.bol || *ahead.cur == '\0';
}

/*
 * Skip the rest of the line, after an error in a directive, without scanning
 * its tokens: what is wrong with them doesn't matter any more. A comment on it
 * may end on a later line, but one that a string seems to start is none.
 */
void skip_line(struct scanner *s)
{
    char quote = '\0';

    while (*s->cur != '\n' && *s->cur != '\0') {
        if (quote == '\0' && *s->cur == '/' && peek_char(s, 1) == '*') {
            skip_comment(s);
            continue;
        }
        if (quote == '\0' && *s->cur == '/' && peek_char(s, 1) == '/') {
            skip_line_comment(s);
            continue;
        }
        if (*s->cur == quote)
            quote = '\0';
        else if (quote == '\0' && (*s->cur == '"' || *s->cur == '\''))
            quote = *s->cur;
        else if (quote != '\0' && *s->cur == '\\' && peek_char(s, 1) != '\n' && peek_char(s, 1) != '\0')
            next_char(s);
        next_char(s);
    }
}

/* Consume the current character if it is c. */
static int match(struct scanner *s, char c)
{
    if (*s->cur != c)
        return 0;
    next_char(s);
    return 1;
}

static int is_digit(char c)
{
    return isdigit((unsigned char)c);
}

static int is_hex_digit(char c)
{
    return isxdigit((unsigned char)c);
}

/*
 * Scan an exponent's sign and digits, after its letter: e or E in a decimal
 * floating constant, p or P in a hex one. The digits are decimal in both.
 */
static void scan_exponent(struct scanner *s)
{
    if (!match(s, '+'))
        match(s, '-');
    if (!is_digit(*s->cur))
        scan_error(s, s->line, s->col, "exponent has no digits");
    while (is_digit(*s->cur))
        next_char(s);
}

/*
 * Scan what follows 0x or 0X: a hex integer, or a hex floating constant (C99)
 * if a '.' or a binary exponent follows the digits.
 *
 * hex-floating-constant:
 *     '0x' hex-fraction binary-exponent
 *     '0x' hex-digit+ binary-exponent
 *
 * hex-fraction:
 *     hex-digit* '.' hex-digit+
 *     hex-digit+ '.'
 *
 * binary-exponent:
 *     ('p' | 'P') ('+' | '-')? digit+
 *
 * The exponent is a power of 2, and it is required: without it, the f in
 * 0x1.f could be a digit or a suffix.
 */
static enum token_kind scan_hex_number(struct scanner *s)
{
    int digits = 0;
    int line = s->line;
    int col = s->col;

    while (is_hex_digit(*s->cur)) {
        next_char(s);
        digits = 1;
    }
    if (match(s, '.')) {
        while (is_hex_digit(*s->cur)) {
            next_char(s);
            digits = 1;
        }
        if (digits && *s->cur != 'p' && *s->cur != 'P')
            scan_error(s, s->line, s->col, "hex floating constant has no exponent");
    }
    if (!digits)
        scan_error(s, line, col, "hex constant has no digits");
    if (match(s, 'p') || match(s, 'P')) {
        scan_exponent(s);
        return TOK_FLOATCONST;
    }
    return TOK_NUMBER;
}

/*
 * binary-constant:
 *     ('0b' | '0B') binary-digit+
 *
 * GNU C's binary integer constant, as in 0b101, after its 0b; a digit that
 * is no binary one is reported, the first of them.
 */
static enum token_kind scan_binary_number(struct scanner *s)
{
    int bad = 0;

    while (is_digit(*s->cur)) {
        if (*s->cur > '1' && !bad) {
            scan_error(s, s->line, s->col, "invalid digit '%c' in binary constant", *s->cur);
            bad = 1;
        }
        next_char(s);
    }
    return TOK_NUMBER;
}

/*
 * Scan a number: an integer constant, or a floating constant if a '.' or an
 * exponent follows the digits. A number is hex after 0x or 0X (see
 * scan_hex_number), octal after a leading 0 (so 0 itself is octal), decimal
 * otherwise. In GNU C, it is binary after 0b or 0B and a digit (see
 * scan_binary_number); without the digit, the b is a suffix, and invalid.
 *
 * floating-constant:
 *     fraction exponent?
 *     digit+ exponent
 *     hex-floating-constant
 *
 * fraction:
 *     digit* '.' digit+
 *     digit+ '.'
 *
 * exponent:
 *     ('e' | 'E') ('+' | '-')? digit+
 *
 * Only what follows the digits tells the two apart, so a digit that is bad
 * in octal is reported after them, and only for an integer: 08 is an error,
 * 08.5 and 08e1 are fine.
 */
static enum token_kind scan_number(struct scanner *s)
{
    int octal;
    int floating = 0;
    char bad = '\0';
    int bad_line = 0;
    int bad_col = 0;

    if (*s->cur == '0' && (peek_char(s, 1) == 'x' || peek_char(s, 1) == 'X')) {
        next_char(s);
        next_char(s);
        return scan_hex_number(s);
    }
    if (s->gnu && *s->cur == '0' && (peek_char(s, 1) == 'b' || peek_char(s, 1) == 'B') && is_digit(peek_char(s, 2))) {
        next_char(s);
        next_char(s);
        return scan_binary_number(s);
    }
    octal = *s->cur == '0';
    while (is_digit(*s->cur)) {
        if (octal && *s->cur > '7' && bad == '\0') {
            bad = *s->cur;
            bad_line = s->line;
            bad_col = s->col;
        }
        next_char(s);
    }
    if (match(s, '.')) {
        while (is_digit(*s->cur))
            next_char(s);
        floating = 1;
    }
    if (match(s, 'e') || match(s, 'E')) {
        scan_exponent(s);
        floating = 1;
    }
    if (floating)
        return TOK_FLOATCONST;
    if (bad != '\0')
        scan_error(s, bad_line, bad_col, "invalid digit '%c' in octal constant", bad);
    return TOK_NUMBER;
}

static int is_ident_start(char c)
{
    return isalpha((unsigned char)c) || c == '_';
}

static int is_ident_char(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

/*
 * pp-number:
 *     digit
 *     '.' digit
 *     pp-number (digit | identifier-nondigit | '.')
 *     pp-number ('e' | 'E' | 'p' | 'P') ('+' | '-')
 *
 * Scan a number as the preprocessor reads it (C99 6.4.8), from its first digit,
 * or the '.' before it. It takes in more than any constant does: 1.2.3, 9p and
 * 0x1e+1 are each one token. Only a pp-number that reaches the parser, or an
 * #if, must be a constant: see number_kind. A macro's argument or a name made
 * with ## may be any of them, and -E prints them as they are.
 */
static void scan_pp_number(struct scanner *s)
{
    char c;

    next_char(s);
    for (;;) {
        c = *s->cur;
        if ((c == 'e' || c == 'E' || c == 'p' || c == 'P') && (peek_char(s, 1) == '+' || peek_char(s, 1) == '-')) {
            next_char(s);
            next_char(s);
        } else if (is_ident_char(c) || c == '.') {
            next_char(s);
        } else {
            break;
        }
    }
}

/*
 * integer-suffix:
 *     unsigned-suffix long-suffix?
 *     long-suffix unsigned-suffix?
 * long-suffix:
 *     'l' | 'L' | 'll' | 'LL'
 *
 * u or U, a long suffix, or one of each in either order. ll and LL are C99's
 * long long; their two letters must have the same case, so lL is invalid. If a
 * letter or digit still follows, the whole suffix is reported, e.g. "abc" in
 * 123abc.
 */
static void scan_int_suffix(struct scanner *s)
{
    const char *start = s->cur;
    int line = s->line;
    int col = s->col;
    int u = 0;
    int l = 0;
    const char *end;

    for (;;) {
        if (!u && (*s->cur == 'u' || *s->cur == 'U')) {
            u = 1;
        } else if (!l && (*s->cur == 'l' || *s->cur == 'L')) {
            l = 1;
            if (peek_char(s, 1) == *s->cur)     /* ll or LL */
                next_char(s);
        } else {
            break;
        }
        next_char(s);
    }
    if (is_ident_char(*s->cur)) {
        for (end = s->cur; is_ident_char(*end); end++)
            ;
        scan_error(s, line, col, "invalid suffix \"%.*s\" on integer constant", (int)(end - start), start);
    }
}

/*
 * floating-suffix:
 *     'f' | 'F' | 'l' | 'L'
 *
 * f or F makes the constant a float, l or L a long double; at most one of
 * them. As for integers, if a letter or digit still follows, the whole suffix
 * is reported, e.g. "u" in 1.5u.
 */
static void scan_float_suffix(struct scanner *s)
{
    const char *start = s->cur;
    int line = s->line;
    int col = s->col;
    const char *end;

    if (*s->cur == 'f' || *s->cur == 'F' || *s->cur == 'l' || *s->cur == 'L')
        next_char(s);
    if (is_ident_char(*s->cur)) {
        for (end = s->cur; is_ident_char(*end); end++)
            ;
        scan_error(s, line, col, "invalid suffix \"%.*s\" on floating constant", (int)(end - start), start);
    }
}

/*
 * Which constant the pp-number t is, TOK_NUMBER or TOK_FLOATCONST (C99 6.4.4.1,
 * 6.4.4.2): it is scanned again by the rules of the constants, and must be one
 * exactly, or it is reported, at its start, as GCC does. That is the same
 * place for one a macro made, which is in no file. Only the first thing wrong
 * with it is. gnu says whether GNU C's constants are too.
 */
enum token_kind number_kind(const struct token *t, int gnu)
{
    struct scanner sc;
    enum token_kind kind;
    char *text = grow(NULL, t->len + 1);    /* the spelling, as a splice may be in it */
    int i, len = 0, before = error_count();

    for (i = 0; i < t->len; i++) {
        if (t->start[i] == '\\' && t->start[i + 1] == '\n')
            i++;
        else
            text[len++] = t->start[i];
    }
    text[len] = '\0';
    scanner_init(&sc, t->file, text);
    sc.origin = t;
    sc.gnu = gnu;
    kind = scan_number(&sc);
    if (error_count() == before && kind == TOK_NUMBER)
        scan_int_suffix(&sc);
    else if (error_count() == before)
        scan_float_suffix(&sc);
    if (error_count() == before && *sc.cur != '\0')
        scan_error(&sc, 0, 0, "'%s' is not a valid number", text);
    free(text);
    return kind;
}

static int is_octal_digit(char c)
{
    return c >= '0' && c <= '7';
}

/*
 * Scan an escape sequence; s->cur points at the backslash.
 *
 * escape-sequence:
 *     simple-escape-sequence
 *     '\' octal-digit octal-digit? octal-digit?
 *     '\x' hex-digit+
 *
 * simple-escape-sequence: one of
 *     \' \" \? \\ \a \b \f \n \r \t \v
 *
 * GNU C has \e and \E too, the escape character.
 *
 * An octal escape stops after three digits, a hex escape only at the first
 * non-hex character. Whether the value fits in a char is checked later.
 */
static void scan_escape(struct scanner *s)
{
    int line = s->line;
    int col = s->col;

    next_char(s);   /* '\\' */
    switch (*s->cur) {
    case '\'':
    case '"':
    case '?':
    case '\\':
    case 'a':
    case 'b':
    case 'f':
    case 'n':
    case 'r':
    case 't':
    case 'v':
        next_char(s);
        break;
    case 'e':
    case 'E':
        if (!s->gnu)
            scan_error(s, line, col, "unknown escape sequence: '\\%c'", *s->cur);
        next_char(s);
        break;
    case 'x':
        next_char(s);
        if (!is_hex_digit(*s->cur))
            scan_error(s, line, col, "\\x used with no following hex digits");
        while (is_hex_digit(*s->cur))
            next_char(s);
        break;
    case '\0':
    case '\n':
        /* the caller reports the missing closing quote */
        break;
    default:
        if (!is_octal_digit(*s->cur)) {
            scan_error(s, line, col, "unknown escape sequence: '\\%c'", *s->cur);
            next_char(s);
            break;
        }
        next_char(s);
        if (is_octal_digit(*s->cur))
            next_char(s);
        if (is_octal_digit(*s->cur))
            next_char(s);
    }
}

/*
 * Scan the rest of a character constant or string literal, up to and including
 * the closing quote; the opening one is consumed. Neither may span lines: one
 * with no closing quote ends with its line.
 */
static void scan_quoted(struct scanner *s, char quote, int line, int col)
{
    while (*s->cur != quote) {
        if (*s->cur == '\0' || *s->cur == '\n') {
            scan_error(s, line, col, "missing terminating %c character", quote);
            return;
        }
        if (*s->cur == '\\')
            scan_escape(s);
        else
            next_char(s);
    }
    next_char(s);   /* the closing quote */
}

/*
 * 'ab' is valid: C89 leaves the value of a multi-character constant to the
 * implementation, but not its syntax. '' is not, while "" is a valid string.
 */
static void scan_char_const(struct scanner *s, int line, int col)
{
    if (*s->cur == '\'')
        scan_error(s, line, col, "empty character constant");
    scan_quoted(s, '\'', line, col);
}

/* Byte i of the word start, of len bytes, or '\0' past its end, which no name has. */
static char at(const char *start, size_t len, size_t i)
{
    return i < len ? start[i] : '\0';
}

/*
 * kind if the word start, of len bytes, goes on from byte pos as rest does and
 * ends there; else TOK_IDENT. Its first pos bytes have matched the keyword's,
 * so it has at least that many: at() gives none past its end.
 */
static enum token_kind ends(const char *start, size_t len, size_t pos, const char *rest, enum token_kind kind)
{
    return strncmp(rest, start + pos, len - pos) == 0 && rest[len - pos] == '\0' ? kind : TOK_IDENT;
}

/*
 * An identifier spelled like a keyword is that keyword. Every identifier is
 * looked up, and most are not keywords, so the word's letters are read in
 * turn, each choosing among the keywords that start so, until one is left,
 * whose remaining letters the word must end with. Most names are told from
 * every keyword by their first letter or two.
 */
static enum token_kind keyword_or_ident(const char *s, size_t len)
{
    switch (at(s, len, 0)) {
    case '_':
        switch (at(s, len, 1)) {
        case 'A':
            return ends(s, len, 2, "lignof", TOK_ALIGNOF);
        case 'B':
            return ends(s, len, 2, "ool", TOK_BOOL);
        case 'C':
            return ends(s, len, 2, "omplex", TOK_COMPLEX);
        case 'G':
            return ends(s, len, 2, "eneric", TOK_GENERIC);
        case 'S':
            return ends(s, len, 2, "tatic_assert", TOK_STATIC_ASSERT);
        case '_':
            switch (at(s, len, 2)) {
            case 'b':       /* __builtin_, then o or v */
                if (at(s, len, 10) == 'o')
                    return ends(s, len, 3, "uiltin_offsetof", TOK_BUILTIN_OFFSETOF);
                return ends(s, len, 3, "uiltin_va_arg", TOK_BUILTIN_VA_ARG);
            case 'e':
                return ends(s, len, 3, "xtension__", TOK_EXTENSION);
            case 'r':       /* __restrict, GCC's spelling of restrict, which some headers use */
                return ends(s, len, 3, "estrict", TOK_RESTRICT);
            }
        }
        return TOK_IDENT;
    case 'a':
        return ends(s, len, 1, "uto", TOK_AUTO);
    case 'b':
        return ends(s, len, 1, "reak", TOK_BREAK);
    case 'c':
        switch (at(s, len, 1)) {
        case 'a':
            return ends(s, len, 2, "se", TOK_CASE);
        case 'h':
            return ends(s, len, 2, "ar", TOK_CHAR);
        case 'o':
            if (at(s, len, 3) == 's')
                return ends(s, len, 2, "nst", TOK_CONST);
            return ends(s, len, 2, "ntinue", TOK_CONTINUE);
        }
        return TOK_IDENT;
    case 'd':
        if (at(s, len, 1) == 'e')
            return ends(s, len, 2, "fault", TOK_DEFAULT);
        if (at(s, len, 1) == 'o')
            return len == 2 ? TOK_DO : ends(s, len, 2, "uble", TOK_DOUBLE);
        return TOK_IDENT;
    case 'e':
        switch (at(s, len, 1)) {
        case 'l':
            return ends(s, len, 2, "se", TOK_ELSE);
        case 'n':
            return ends(s, len, 2, "um", TOK_ENUM);
        case 'x':
            return ends(s, len, 2, "tern", TOK_EXTERN);
        }
        return TOK_IDENT;
    case 'f':
        if (at(s, len, 1) == 'l')
            return ends(s, len, 2, "oat", TOK_FLOAT);
        return ends(s, len, 1, "or", TOK_FOR);
    case 'g':
        return ends(s, len, 1, "oto", TOK_GOTO);
    case 'i':
        if (at(s, len, 1) == 'f')
            return ends(s, len, 2, "", TOK_IF);
        if (at(s, len, 2) == 'l')
            return ends(s, len, 1, "nline", TOK_INLINE);
        return ends(s, len, 1, "nt", TOK_INT);
    case 'l':
        return ends(s, len, 1, "ong", TOK_LONG);
    case 'r':
        if (at(s, len, 1) != 'e')
            return TOK_IDENT;
        switch (at(s, len, 2)) {
        case 'g':
            return ends(s, len, 3, "ister", TOK_REGISTER);
        case 's':
            return ends(s, len, 3, "trict", TOK_RESTRICT);
        case 't':
            return ends(s, len, 3, "urn", TOK_RETURN);
        }
        return TOK_IDENT;
    case 's':
        switch (at(s, len, 1)) {
        case 'h':
            return ends(s, len, 2, "ort", TOK_SHORT);
        case 'i':
            if (at(s, len, 2) == 'g')
                return ends(s, len, 3, "ned", TOK_SIGNED);
            return ends(s, len, 2, "zeof", TOK_SIZEOF);
        case 't':
            if (at(s, len, 2) == 'a')
                return ends(s, len, 3, "tic", TOK_STATIC);
            return ends(s, len, 2, "ruct", TOK_STRUCT);
        case 'w':
            return ends(s, len, 2, "itch", TOK_SWITCH);
        }
        return TOK_IDENT;
    case 't':
        return ends(s, len, 1, "ypedef", TOK_TYPEDEF);
    case 'u':
        if (at(s, len, 2) == 'i')
            return ends(s, len, 1, "nion", TOK_UNION);
        return ends(s, len, 1, "nsigned", TOK_UNSIGNED);
    case 'v':
        if (at(s, len, 2) == 'i')
            return ends(s, len, 1, "oid", TOK_VOID);
        return ends(s, len, 1, "olatile", TOK_VOLATILE);
    case 'w':
        return ends(s, len, 1, "hile", TOK_WHILE);
    }
    return TOK_IDENT;
}

/*
 * GNU C: kind if the word start, of len bytes, goes on from byte pos as rest
 * does, alone or followed by __; else TOK_IDENT. GCC spells many of its
 * keywords both ways, as __inline and __inline__. As for ends(), the word's
 * first pos bytes have matched.
 */
static enum token_kind ends_maybe_underscores(const char *start, size_t len, size_t pos, const char *rest,
    enum token_kind kind)
{
    if (len >= pos + 2 && start[len - 1] == '_' && start[len - 2] == '_' &&
        ends(start, len - 2, pos, rest, kind) == kind)
        return kind;
    return ends(start, len, pos, rest, kind);
}

/*
 * The kind of the identifier t in GNU C: the keyword it spells if it is one
 * of GCC's other spellings of keywords, such as __volatile__, or of its own
 * keywords, which GNU C has and C doesn't; else TOK_IDENT. chk's C keeps the
 * names reserved to the compiler for what the system headers need, which is
 * only __restrict and __extension__; typeof is C23's, and GNU C's. The word's
 * letters are read in turn, as keyword_or_ident() reads them. Its text stays
 * as written, so an error shows it that way.
 */
static enum token_kind gnu_keyword_or_ident(const struct token *t)
{
    const char *s = t->start;
    size_t len = t->len;

    switch (at(s, len, 0)) {
    case '_':
        if (at(s, len, 1) == 'F') {     /* _Float32, _Float32x, _Float64, _Float64x and _Float128 */
            if (at(s, len, 8) == '8')
                return ends(s, len, 2, "loat128", TOK_FLOATN);
            if (at(s, len, 6) == '3')
                return ends(s, len, 2, at(s, len, 8) == 'x' ? "loat32x" : "loat32", TOK_FLOATN);
            return ends(s, len, 2, at(s, len, 8) == 'x' ? "loat64x" : "loat64", TOK_FLOATN);
        }
        if (at(s, len, 1) != '_')
            return TOK_IDENT;
        switch (at(s, len, 2)) {
        case 'a':
            switch (at(s, len, 3)) {
            case 'l':
                return ends_maybe_underscores(s, len, 3, "lignof", TOK_ALIGNOF);
            case 's':
                return ends_maybe_underscores(s, len, 3, "sm", TOK_ASM);
            case 't':
                return ends_maybe_underscores(s, len, 3, "ttribute", TOK_ATTRIBUTE);
            case 'u':
                return ends(s, len, 3, "uto_type", TOK_AUTO_TYPE);
            }
            return TOK_IDENT;
        case 'b':       /* __builtin_, then c, h or t */
            switch (at(s, len, 10)) {
            case 'c':
                return ends(s, len, 3, "uiltin_choose_expr", TOK_CHOOSE_EXPR);
            case 'h':
                return ends(s, len, 3, "uiltin_has_attribute", TOK_HAS_ATTRIBUTE);
            case 't':
                return ends(s, len, 3, "uiltin_types_compatible_p", TOK_TYPES_COMPATIBLE);
            }
            return TOK_IDENT;
        case 'c':
            if (at(s, len, 4) == 'm')
                return ends_maybe_underscores(s, len, 3, "omplex", TOK_COMPLEX);
            return ends_maybe_underscores(s, len, 3, "onst", TOK_CONST);
        case 'i':
            if (at(s, len, 4) == 'l')
                return ends_maybe_underscores(s, len, 3, "nline", TOK_INLINE);
            return ends(s, len, 3, "nt128", TOK_INT128);
        case 'l':
            return ends(s, len, 3, "abel__", TOK_LABEL);
        case 'r':
            return ends(s, len, 3, "estrict__", TOK_RESTRICT);   /* __restrict is C's too: keyword_or_ident() */
        case 's':
            switch (at(s, len, 6)) {
            case 'f':
                return ends(s, len, 3, "eg_fs", TOK_SEG_FS);
            case 'g':
                return ends(s, len, 3, "eg_gs", TOK_SEG_GS);
            }
            return ends_maybe_underscores(s, len, 3, "igned", TOK_SIGNED);
        case 't':
            if (at(s, len, 9) == 'u')       /* __typeof_unqual */
                return ends_maybe_underscores(s, len, 3, "ypeof_unqual", TOK_TYPEOF_UNQUAL);
            return ends_maybe_underscores(s, len, 3, "ypeof", TOK_TYPEOF);
        case 'v':
            return ends_maybe_underscores(s, len, 3, "olatile", TOK_VOLATILE);
        }
        return TOK_IDENT;
    case 'a':
        return ends(s, len, 1, "sm", TOK_ASM);
    case 't':
        return ends(s, len, 1, "ypeof", TOK_TYPEOF);
    }
    return TOK_IDENT;
}

/*
 * A name always spells the same keyword, if any. Keep the two answers apart:
 * the scanner needs C's even in GNU C, where the parser recognizes extra
 * keywords only after preprocessing. TOK_IDENT and the keyword kinds fit in
 * a byte. Zero (TOK_EOF) means not looked up yet.
 */
struct keyword {
    unsigned char c;
    unsigned char gnu;
};

static struct keyword *keywords;
static int nkeywords;

static enum token_kind c_keyword(const struct token *t)
{
    int old;

    if (t->name >= nkeywords) {
        old = nkeywords;
        nkeywords = 2 * t->name;
        keywords = grow(keywords, nkeywords * sizeof(*keywords));
        memset(keywords + old, 0, (nkeywords - old) * sizeof(*keywords));
    }
    if (keywords[t->name].c == TOK_EOF)
        keywords[t->name].c = keyword_or_ident(t->start, t->len);
    return keywords[t->name].c;
}

/* The scanner has already made room for this name in c_keyword. */
enum token_kind gnu_keyword(const struct token *t)
{
    if (keywords[t->name].gnu == TOK_EOF)
        keywords[t->name].gnu = gnu_keyword_or_ident(t);
    return keywords[t->name].gnu;
}

/*
 * Give t, which has a splice inside, a copy of its text without the splices,
 * so that the rest of chk sees the token as one word: long_\ and name on the
 * next line make long_name.
 */
static void clean_text(struct token *t)
{
    char *text;
    const char *in;
    int len = 0;

    text = alloc(t->len + 1);
    for (in = t->start; in < t->start + t->len; ) {
        if (splice_length(in) > 0)
            in += splice_length(in);
        else
            text[len++] = *in++;
    }
    text[len] = '\0';
    t->start = text;
    t->len = len;
}

/*
 * Is c a character that skip_to_directive passes over as it is, wherever it
 * comes in a line it skips? Any but whitespace, a '/' that may start a
 * comment, a quote, a '#' that may start a directive, a backslash that may
 * start a splice, and the end of the text.
 */
static int is_skipped_plainly(char c)
{
    switch (c) {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
    case '\v':
    case '\f':
    case '/':
    case '"':
    case '\'':
    case '#':
    case '\\':
    case '\0':
        return 0;
    default:
        return 1;
    }
}

/*
 * Skip text that the preprocessor leaves out, up to the name of the next
 * directive: the 'endif' of #endif. Returns 0 if the file ends first. A '#'
 * with no name after it on its line is skipped too.
 *
 * The text needn't be C, so no tokens are made of it and nothing in it is an
 * error: don't and 08 are fine. Only comments and quotes matter. A '#' inside a
 * comment starts no directive, and a comment doesn't start inside quotes. A
 * quote with no other to close it, as in don't, ends with its line.
 */
int skip_to_directive(struct scanner *s)
{
    struct token t;
    const char *end;
    char c;

    t.bol = 0;
    for (;;) {
        skip_whitespace(s, &t);
        c = *s->cur;
        if (c == '\0')
            return 0;
        next_char(s);
        if (c == '#' && t.bol) {
            t.bol = 0;
            skip_whitespace(s, &t);
            if (!t.bol && is_ident_start(*s->cur))
                return 1;
            continue;   /* t.bol stays: after a '#' alone, a new line has started */
        }
        t.bol = 0;
        if (c == '"' || c == '\'') {
            while (*s->cur != c && *s->cur != '\n' && *s->cur != '\0') {
                if (*s->cur == '\\' && peek_char(s, 1) != '\0')
                    next_char(s);   /* so that \" doesn't close the quotes */
                next_char(s);
            }
            match(s, c);
        } else {
            for (end = s->cur; is_skipped_plainly(*end); end++)
                ;
            advance_run(s, end);
        }
    }
}

void next_token(struct scanner *s, struct token *t)
{
    const char *end;
    char c;
    unsigned hash = NAME_HASH_START;

    t->bol = s->at_start;
    t->space = 0;
    t->noexpand = 0;
    t->name = 0;
    s->at_start = 0;
    skip_whitespace(s, t);
    s->spliced = 0;

    /* Remember where the token starts before consuming it. */
    t->start = s->cur;
    t->file = s->filename;
    t->line = s->line;
    t->col = s->col;

    c = *s->cur;
    if (c == '\0') {
        t->kind = TOK_EOF;
    } else if (c == 'L' && (peek_char(s, 1) == '\'' || peek_char(s, 1) == '"')) {
        /* L'x' and L"x" are wide, of wchar_t: the L is part of the token, not a name */
        next_char(s);
        c = *s->cur;
        next_char(s);
        if (c == '\'') {
            scan_char_const(s, t->line, t->col);
            t->kind = TOK_CHARCONST;
        } else {
            scan_quoted(s, '"', t->line, t->col);
            t->kind = TOK_STRING;
        }
    } else if (is_ident_start(c)) {
        while (is_ident_char(*s->cur)) {   /* again only after a splice */
            for (end = s->cur; is_ident_char(*end); end++)
                hash = NAME_HASH_STEP(hash, *end);
            advance_run(s, end);
        }
        t->kind = TOK_IDENT;     /* or a keyword: that needs the clean text, below */
    } else if (is_digit(c) || (c == '.' && is_digit(peek_char(s, 1)))) {
        scan_pp_number(s);
        t->kind = TOK_PPNUMBER;
    } else {
        next_char(s);
        switch (c) {
        case '(':
            t->kind = TOK_LPAREN;
            break;
        case ')':
            t->kind = TOK_RPAREN;
            break;
        case '{':
            t->kind = TOK_LBRACE;
            break;
        case '}':
            t->kind = TOK_RBRACE;
            break;
        case '[':
            t->kind = TOK_LBRACKET;
            break;
        case ']':
            t->kind = TOK_RBRACKET;
            break;
        case ';':
            t->kind = TOK_SEMI;
            break;
        case ',':
            t->kind = TOK_COMMA;
            break;
        case '?':
            t->kind = TOK_QUESTION;
            break;
        case ':':
            t->kind = TOK_COLON;
            break;
        case '.':
            /* a '.' before a digit starts a number, .5: that was scanned above */
            if (*s->cur == '.' && peek_char(s, 1) == '.') {     /* ..., but .. is two dots */
                next_char(s);
                next_char(s);
                t->kind = TOK_ELLIPSIS;
            } else {
                t->kind = TOK_DOT;
            }
            break;
        case '+':
            if (match(s, '+'))
                t->kind = TOK_INC;
            else
                t->kind = match(s, '=') ? TOK_PLUS_ASSIGN : TOK_PLUS;
            break;
        case '-':
            if (match(s, '-'))
                t->kind = TOK_DEC;
            else if (match(s, '>'))
                t->kind = TOK_ARROW;
            else
                t->kind = match(s, '=') ? TOK_MINUS_ASSIGN : TOK_MINUS;
            break;
        case '*':
            t->kind = match(s, '=') ? TOK_STAR_ASSIGN : TOK_STAR;
            break;
        case '/':
            /* a comment would already have been skipped as whitespace */
            t->kind = match(s, '=') ? TOK_SLASH_ASSIGN : TOK_SLASH;
            break;
        case '%':
            t->kind = match(s, '=') ? TOK_PERCENT_ASSIGN : TOK_PERCENT;
            break;
        case '!':
            t->kind = match(s, '=') ? TOK_NE : TOK_BANG;
            break;
        case '~':
            t->kind = TOK_TILDE;
            break;
        case '<':
            if (match(s, '<'))
                t->kind = match(s, '=') ? TOK_SHL_ASSIGN : TOK_SHL;
            else
                t->kind = match(s, '=') ? TOK_LE : TOK_LT;
            break;
        case '>':
            if (match(s, '>'))
                t->kind = match(s, '=') ? TOK_SHR_ASSIGN : TOK_SHR;
            else
                t->kind = match(s, '=') ? TOK_GE : TOK_GT;
            break;
        case '=':
            t->kind = match(s, '=') ? TOK_EQ : TOK_ASSIGN;
            break;
        case '&':
            if (match(s, '&'))
                t->kind = TOK_ANDAND;
            else
                t->kind = match(s, '=') ? TOK_AMP_ASSIGN : TOK_AMP;
            break;
        case '|':
            if (match(s, '|'))
                t->kind = TOK_OROR;
            else
                t->kind = match(s, '=') ? TOK_PIPE_ASSIGN : TOK_PIPE;
            break;
        case '\'':
            scan_char_const(s, t->line, t->col);
            t->kind = TOK_CHARCONST;
            break;
        case '"':
            scan_quoted(s, '"', t->line, t->col);
            t->kind = TOK_STRING;
            break;
        case '^':
            t->kind = match(s, '=') ? TOK_CARET_ASSIGN : TOK_CARET;
            break;
        case '#':
            t->kind = match(s, '#') ? TOK_HASHHASH : TOK_HASH;
            break;
        default:
            t->kind = TOK_OTHER;     /* a preprocessing token, as in a macro for the assembler */
        }
    }

    t->len = s->cur - t->start;
    if (s->spliced)
        clean_text(t);
    if (t->kind == TOK_IDENT) {
        t->name = hashed_name_number(t->start, t->len, hash);
        t->kind = c_keyword(t);
    }
}

/*
 * header-name:
 *     '<' h-char+ '>'
 *
 * The next token after #include: a header name if it starts with '<', or else
 * whatever next_token finds, such as the string of #include "file". Anywhere
 * else, <stdio.h> is several tokens, so the preprocessor asks for this one
 * where it can be (C99 6.4.7). Like a string it ends with its line, but it has
 * no escapes: a '\' is a character like any other. h-char+ is checked by the
 * caller, which reports an empty name. One with no '>' ends with its line.
 */
struct token next_header_name(struct scanner *s)
{
    struct scanner ahead = *s;
    struct token t;

    t.bol = 0;
    skip_whitespace(&ahead, &t);
    next_token(s, &t);
    if (*ahead.cur != '<')
        return t;
    /* The '<', or a punctuator that starts with it: the start is what counts. */
    t.kind = TOK_HEADER_NAME;
    while (*s->cur != '>') {
        if (*s->cur == '\0' || *s->cur == '\n') {
            scan_error(s, t.line, t.col, "missing terminating > character");
            break;
        }
        next_char(s);
    }
    match(s, '>');
    t.len = s->cur - t.start;
    if (s->spliced)
        clean_text(&t);
    return t;
}

const char *token_name(enum token_kind kind)
{
    switch (kind) {
    case TOK_EOF:
        return "end of file";
    case TOK_IDENT:
        return "identifier";
    case TOK_NUMBER:
        return "number";
    case TOK_FLOATCONST:
        return "floating constant";
    case TOK_PPNUMBER:
        return "number";
    case TOK_CHARCONST:
        return "character constant";
    case TOK_STRING:
        return "string literal";
    case TOK_BOOL:
        return "'_Bool'";
    case TOK_COMPLEX:
        return "'_Complex'";
    case TOK_STATIC_ASSERT:
        return "'_Static_assert'";
    case TOK_ALIGNOF:
        return "'_Alignof'";
    case TOK_GENERIC:
        return "'_Generic'";
    case TOK_BUILTIN_OFFSETOF:
        return "'__builtin_offsetof'";
    case TOK_INT128:
        return "'__int128'";
    case TOK_FLOATN:
        return "'_FloatN'";
    case TOK_LABEL:
        return "'__label__'";
    case TOK_SEG_FS:
        return "'__seg_fs'";
    case TOK_SEG_GS:
        return "'__seg_gs'";
    case TOK_TYPES_COMPATIBLE:
        return "'__builtin_types_compatible_p'";
    case TOK_CHOOSE_EXPR:
        return "'__builtin_choose_expr'";
    case TOK_HAS_ATTRIBUTE:
        return "'__builtin_has_attribute'";
    case TOK_BUILTIN_VA_ARG:
        return "'__builtin_va_arg'";
    case TOK_EXTENSION:
        return "'__extension__'";
    case TOK_ASM:
        return "'asm'";
    case TOK_AUTO_TYPE:
        return "'__auto_type'";
    case TOK_ATTRIBUTE:
        return "'__attribute__'";
    case TOK_TYPEOF:
        return "'typeof'";
    case TOK_TYPEOF_UNQUAL:
        return "'__typeof_unqual__'";
    case TOK_AUTO:
        return "'auto'";
    case TOK_BREAK:
        return "'break'";
    case TOK_CASE:
        return "'case'";
    case TOK_CHAR:
        return "'char'";
    case TOK_CONST:
        return "'const'";
    case TOK_CONTINUE:
        return "'continue'";
    case TOK_DEFAULT:
        return "'default'";
    case TOK_DO:
        return "'do'";
    case TOK_DOUBLE:
        return "'double'";
    case TOK_ELSE:
        return "'else'";
    case TOK_ENUM:
        return "'enum'";
    case TOK_EXTERN:
        return "'extern'";
    case TOK_FLOAT:
        return "'float'";
    case TOK_FOR:
        return "'for'";
    case TOK_GOTO:
        return "'goto'";
    case TOK_IF:
        return "'if'";
    case TOK_INLINE:
        return "'inline'";
    case TOK_INT:
        return "'int'";
    case TOK_LONG:
        return "'long'";
    case TOK_REGISTER:
        return "'register'";
    case TOK_RESTRICT:
        return "'restrict'";
    case TOK_RETURN:
        return "'return'";
    case TOK_SHORT:
        return "'short'";
    case TOK_SIGNED:
        return "'signed'";
    case TOK_SIZEOF:
        return "'sizeof'";
    case TOK_STATIC:
        return "'static'";
    case TOK_STRUCT:
        return "'struct'";
    case TOK_SWITCH:
        return "'switch'";
    case TOK_TYPEDEF:
        return "'typedef'";
    case TOK_UNION:
        return "'union'";
    case TOK_UNSIGNED:
        return "'unsigned'";
    case TOK_VOID:
        return "'void'";
    case TOK_VOLATILE:
        return "'volatile'";
    case TOK_WHILE:
        return "'while'";
    case TOK_LPAREN:
        return "'('";
    case TOK_RPAREN:
        return "')'";
    case TOK_LBRACE:
        return "'{'";
    case TOK_RBRACE:
        return "'}'";
    case TOK_LBRACKET:
        return "'['";
    case TOK_RBRACKET:
        return "']'";
    case TOK_SEMI:
        return "';'";
    case TOK_COMMA:
        return "','";
    case TOK_QUESTION:
        return "'?'";
    case TOK_COLON:
        return "':'";
    case TOK_DOT:
        return "'.'";
    case TOK_ELLIPSIS:
        return "'...'";
    case TOK_ARROW:
        return "'->'";
    case TOK_PLUS:
        return "'+'";
    case TOK_MINUS:
        return "'-'";
    case TOK_INC:
        return "'++'";
    case TOK_DEC:
        return "'--'";
    case TOK_STAR:
        return "'*'";
    case TOK_SLASH:
        return "'/'";
    case TOK_PERCENT:
        return "'%'";
    case TOK_BANG:
        return "'!'";
    case TOK_TILDE:
        return "'~'";
    case TOK_LT:
        return "'<'";
    case TOK_GT:
        return "'>'";
    case TOK_LE:
        return "'<='";
    case TOK_GE:
        return "'>='";
    case TOK_SHL:
        return "'<<'";
    case TOK_SHR:
        return "'>>'";
    case TOK_EQ:
        return "'=='";
    case TOK_NE:
        return "'!='";
    case TOK_ASSIGN:
        return "'='";
    case TOK_PLUS_ASSIGN:
        return "'+='";
    case TOK_MINUS_ASSIGN:
        return "'-='";
    case TOK_STAR_ASSIGN:
        return "'*='";
    case TOK_SLASH_ASSIGN:
        return "'/='";
    case TOK_PERCENT_ASSIGN:
        return "'%='";
    case TOK_AMP_ASSIGN:
        return "'&='";
    case TOK_CARET_ASSIGN:
        return "'^='";
    case TOK_HASH:
        return "'#'";
    case TOK_HASHHASH:
        return "'##'";
    case TOK_HEADER_NAME:
        return "header name";
    case TOK_OTHER:
        return "character";
    case TOK_PIPE_ASSIGN:
        return "'|='";
    case TOK_SHL_ASSIGN:
        return "'<<='";
    case TOK_SHR_ASSIGN:
        return "'>>='";
    case TOK_AMP:
        return "'&'";
    case TOK_PIPE:
        return "'|'";
    case TOK_CARET:
        return "'^'";
    case TOK_ANDAND:
        return "'&&'";
    case TOK_OROR:
        return "'||'";
    }
    return "?";
}
