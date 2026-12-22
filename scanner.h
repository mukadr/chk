#ifndef SCANNER_H
#define SCANNER_H

enum token_kind {
    TOK_EOF,
    TOK_IDENT,
    TOK_NUMBER,
    TOK_FLOATCONST,
    TOK_PPNUMBER,       /* a number as the preprocessor reads it, whichever of the two it turns out to be */
    TOK_CHARCONST,
    TOK_STRING,

    /* keywords */
    TOK_BOOL,       /* _Bool (C99) */
    TOK_COMPLEX,    /* _Complex (C99) */
    TOK_STATIC_ASSERT,  /* _Static_assert (C11) */
    TOK_ALIGNOF,        /* _Alignof (C11) */
    TOK_GENERIC,        /* _Generic (C11) */
    TOK_BUILTIN_OFFSETOF,   /* __builtin_offsetof, GCC's, for offsetof */
    TOK_BUILTIN_VA_ARG,     /* __builtin_va_arg, GCC's, for va_arg */
    TOK_TYPES_COMPATIBLE,   /* __builtin_types_compatible_p, GNU C's */
    TOK_CHOOSE_EXPR,        /* __builtin_choose_expr, GNU C's */
    TOK_HAS_ATTRIBUTE,      /* __builtin_has_attribute, GNU C's */
    TOK_INT128,             /* __int128, GNU C's */
    TOK_FLOATN,             /* _Float32, _Float64, _Float128, _Float32x, _Float64x: GNU C's */
    TOK_LABEL,              /* __label__, GNU C's */
    TOK_SEG_FS,             /* __seg_fs, GNU C's on x86 */
    TOK_SEG_GS,             /* __seg_gs, GNU C's on x86 */
    TOK_EXTENSION,          /* __extension__, GCC's */
    TOK_ASM,                /* asm, __asm__, GNU C's */
    TOK_AUTO_TYPE,          /* __auto_type, GNU C's */
    TOK_ATTRIBUTE,          /* __attribute__, GCC's, a keyword in GNU C only */
    TOK_TYPEOF,             /* typeof, __typeof__, GNU C's */
    TOK_TYPEOF_UNQUAL,      /* __typeof_unqual__, GNU C's */
    TOK_AUTO,
    TOK_BREAK,
    TOK_CASE,
    TOK_CHAR,
    TOK_CONST,
    TOK_CONTINUE,
    TOK_DEFAULT,
    TOK_DO,
    TOK_DOUBLE,
    TOK_ELSE,
    TOK_ENUM,
    TOK_EXTERN,
    TOK_FLOAT,
    TOK_FOR,
    TOK_GOTO,
    TOK_IF,
    TOK_INLINE,
    TOK_INT,
    TOK_LONG,
    TOK_REGISTER,
    TOK_RESTRICT,
    TOK_RETURN,
    TOK_SHORT,
    TOK_SIGNED,
    TOK_SIZEOF,
    TOK_STATIC,
    TOK_STRUCT,
    TOK_SWITCH,
    TOK_TYPEDEF,
    TOK_UNION,
    TOK_UNSIGNED,
    TOK_VOID,
    TOK_VOLATILE,
    TOK_WHILE,

    /* punctuators */
    TOK_LPAREN,     /* the brackets, up to TOK_RBRACKET, stay together: see advance in parser.c */
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_SEMI,
    TOK_COMMA,
    TOK_QUESTION,
    TOK_COLON,
    TOK_DOT,
    TOK_ELLIPSIS,
    TOK_ARROW,
    TOK_PLUS,
    TOK_MINUS,
    TOK_INC,
    TOK_DEC,
    TOK_STAR,
    TOK_SLASH,
    TOK_PERCENT,
    TOK_BANG,
    TOK_TILDE,
    TOK_LT,
    TOK_GT,
    TOK_LE,
    TOK_GE,
    TOK_SHL,
    TOK_SHR,
    TOK_EQ,
    TOK_NE,
    TOK_ASSIGN,
    TOK_PLUS_ASSIGN,
    TOK_MINUS_ASSIGN,
    TOK_STAR_ASSIGN,
    TOK_SLASH_ASSIGN,
    TOK_PERCENT_ASSIGN,
    TOK_AMP_ASSIGN,
    TOK_CARET_ASSIGN,
    TOK_PIPE_ASSIGN,
    TOK_SHL_ASSIGN,
    TOK_SHR_ASSIGN,
    TOK_AMP,
    TOK_PIPE,
    TOK_CARET,
    TOK_ANDAND,
    TOK_OROR,
    TOK_HASH,       /* # and ##, which only the preprocessor reads */
    TOK_HASHHASH,
    TOK_HEADER_NAME,    /* <stdio.h>, only after #include: see next_header_name */
    TOK_OTHER           /* a character that is no other token, such as @ (C99 6.4): the parser rejects it */
};

/*
 * A token. There are many of them, in lists and in every node of the tree, so
 * the fields are ordered to leave no gaps between them, and the flags are one
 * bit each: 40 bytes on a 64-bit machine.
 */
struct token {
    const char *start;
    const char *file;       /* the name of the file it is in, for errors */
    enum token_kind kind;
    int len;
    int line;
    int col;
    int name;               /* the number of an identifier's or a keyword's text: see names.c. Otherwise 0 */
    unsigned bol : 1;       /* 1 if the token is the first on its line, as a directive's '#' must be */
    unsigned space : 1;     /* 1 if whitespace, a newline or a comment comes before it */
    unsigned noexpand : 1;  /* 1 for a macro's name that must never be expanded: see pp.c */
};

struct scanner {
    const char *filename;
    const char *cur;        /* never at a splice: next_char steps over them */
    int line;               /* where cur is in the file as written */
    int col;
    int at_start;           /* 1 until the first token: it starts a line too */
    int spliced;            /* 1 if a splice was stepped over in the current token */
    const struct token *origin;     /* where to report errors in text that is in no file, or NULL */
    int gnu;                /* GNU C's constants: 0b101 */
};

void scanner_init(struct scanner *s, const char *filename, const char *src);
void next_token(struct scanner *s, struct token *t);
struct token next_header_name(struct scanner *s);
int at_line_end(const struct scanner *s);
int skip_to_directive(struct scanner *s);
void skip_line(struct scanner *s);
enum token_kind number_kind(const struct token *t, int gnu);
enum token_kind gnu_keyword(const struct token *t);
const char *token_name(enum token_kind kind);

#endif
