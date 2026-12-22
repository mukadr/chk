#ifndef AST_H
#define AST_H

#include "scanner.h"
#include "type.h"

/*
 * The syntax tree. One generic node struct serves every kind; a field is
 * added only when a step needs it (see ROADMAP.md). Nodes are never freed.
 *
 * A list hangs off a child pointer and is chained through next.
 * The child pointers are reused per kind:
 *
 *     unit    lhs: external declarations
 *     var     type, tok: the name, storage, is_inline; lhs: the initializer, or NULL
 *     init    lhs: the initializers in a brace list, each an expression, an init node or a
 *             designation
 *     designation
 *             lhs: the designators, in order; rhs: the initializer (C99)
 *     designator
 *             tok: the member's name, for .x; or lhs: the index, for [i]; rhs: the
 *             range's high end, for GNU C's [a ... b], whose low end lhs is
 *     func    type: the return type; tok: the name, storage, is_inline; lhs: parameters;
 *             rhs: block, or NULL for a declaration. Any declarator of function type.
 *     param   type, tok: the name, or len 0 if unnamed; storage, is_inline
 *     ellipsis
 *             the '...' that ends a parameter list, after the last param node
 *     typedef type: the type the name stands for; tok: the name; is_inline, an error
 *     struct, union
 *             tok: the tag, or len 0 if untagged; lhs: the fields of its body, or NULL for
 *             struct S;, which declares only the tag. A nested struct comes before its field.
 *     enum    tok: the tag, or len 0 if untagged; lhs: the enumerators of its body, or NULL
 *     enumerator
 *             tok: the name; lhs: the value, or NULL; type: NULL for an int, or in GNU C the
 *             wider type the semantic phase gives one whose value no int has
 *     field   type, tok: the name, or len 0 for an unnamed bit-field or an anonymous struct or
 *             union (C11); lhs: a bit-field's width, or NULL
 *     static_assert
 *             tok: the keyword, for errors; lhs: the expression; rhs: the message, a string (C11)
 *     attribute
 *             tok: the attribute's name, as written, __packed__ or packed; lhs: its arguments,
 *             expressions (GNU C's __attribute__)
 *     asm     tok: the keyword; asm_quals; lhs: the template, a string; rhs: the operands, in
 *             order: asm_output, then asm_input, then asm_clobber nodes (GNU C)
 *     asm_output, asm_input
 *             tok: the operand's [name], or len 0 if it has none; lhs: the constraint, a string;
 *             rhs: the expression
 *     asm_clobber
 *             lhs: what the asm changes, a string, such as "memory"
 *     asm_goto
 *             tok: a label that asm goto may jump to; decl: the label node
 *     type    type: the type a type-name names, e.g. in sizeof (int *)
 *     block   lhs: declarations, then statements
 *     empty   (the statement ';')
 *     expr    lhs: the expression (an expression statement)
 *     return  lhs: the value, or NULL
 *     break, continue
 *             tok: the keyword, for errors
 *     goto    tok: the label's name
 *     computed_goto
 *             tok: the keyword; lhs: the expression after 'goto *' (GNU C)
 *     label_addr
 *             tok: the label's name, in &&name (GNU C); decl: the label, once checked
 *     label   tok: the name; lhs: the statement the label is on; attrs: GNU C's, after the ':'
 *     if      lhs: the condition; rhs: the then branch; els: the else branch, or NULL
 *     while   lhs: the condition; rhs: the body
 *     switch  lhs: the expression; rhs: the body
 *     case    tok: the keyword, for errors; lhs: the value, or a range; rhs: the statement the
 *             label is on
 *     range   tok: its '...'; lhs: the low end; rhs: the high end (GNU C's case 'a' ... 'z')
 *     stmt_expr
 *             tok: its '(', for errors; lhs: the block, whose last statement, an expression
 *             one, gives its value (GNU C's ({ ... }))
 *     default tok: the keyword, for errors; lhs: the statement the label is on
 *     do      lhs: the body; rhs: the condition (source order)
 *     for     lhs: init, condition, step, each an expr or empty node, and init may be a
 *             decl node (C99); rhs: the body
 *     decl    lhs: the nodes of a declaration in a for header, as a block lists them; def: the
 *             first thing it declares that is no object, a tag, enumerator, typedef or func node
 *
 *     ident   tok: the name; decl: the var, func, param or enumerator node that declares it, the
 *             innermost one in scope where it is used, or NULL if none is
 *     number  tok: the number, as written
 *     char    tok: the character constant, as written, quotes included
 *     string  tok: the string literal, as written, quotes included;
 *             or, for adjacent literals, no tok and lhs: the pieces, each a string
 *     unary   tok: the operator; lhs: the operand, which for sizeof may be a type node
 *     postfix tok: '++' or '--'; lhs: the operand
 *     binary  tok: the operator; lhs, rhs: the operands
 *     assign  tok: '=' or a compound operator such as '+='; lhs: the target; rhs: the value
 *     call    lhs: the function; rhs: arguments
 *     index   lhs: the array (or pointer); rhs: the index
 *     dot     tok: the member's name; lhs: the struct or union
 *     arrow   tok: the member's name; lhs: the pointer to the struct or union
 *     cond    lhs: the condition; rhs: the "then" value, or NULL for the condition's own
 *             (GNU C's a ?: b); els: the "else" value
 *     cast    type: the type cast to; lhs: the operand
 *     compound
 *             type: the object's type; lhs: its init node (C99: (int[]) { 1, 2 })
 *     va_arg  type: the type asked for; lhs: the va_list (GCC's __builtin_va_arg)
 *     offsetof
 *             type: the struct or union; lhs: designators, the first for the member's
 *             name, as in a designation (GCC's __builtin_offsetof)
 *     label_decl
 *             tok: a name __label__ declares at the start of a block (GNU C); decl:
 *             its label, once checked
 *     generic tok: the keyword; lhs: the controlling expression; rhs: its
 *             generic_assoc nodes; decl: the one it selects, once checked (C11)
 *     generic_assoc
 *             tok: where it starts; lhs: its type node, or NULL for default;
 *             rhs: its expression
 *     types_compatible
 *             tok: the keyword; lhs, rhs: the two type nodes (GNU C's
 *             __builtin_types_compatible_p)
 *     choose_expr
 *             tok: the keyword; lhs: the condition; rhs, els: the two expressions;
 *             decl: the one it chooses, once checked (GNU C's __builtin_choose_expr)
 *     has_attribute
 *             tok: the keyword; lhs: a type node, or an expression; rhs: the attribute node
 *             asked about (GNU C's __builtin_has_attribute)
 */

enum node_kind {
    NODE_ARROW,
    NODE_ASM,
    NODE_ASM_CLOBBER,
    NODE_ASM_GOTO,
    NODE_ASM_INPUT,
    NODE_ASM_OUTPUT,
    NODE_ASSIGN,
    NODE_ATTRIBUTE,
    NODE_BINARY,
    NODE_BLOCK,
    NODE_BREAK,
    NODE_CALL,
    NODE_CASE,
    NODE_CAST,
    NODE_CHAR,
    NODE_CHOOSE_EXPR,
    NODE_COMPOUND,
    NODE_COMPUTED_GOTO,
    NODE_COND,
    NODE_CONTINUE,
    NODE_DECL,
    NODE_DEFAULT,
    NODE_DESIGNATION,
    NODE_DESIGNATOR,
    NODE_DOT,
    NODE_DO,
    NODE_ELLIPSIS,
    NODE_EMPTY,
    NODE_ENUM,
    NODE_ENUMERATOR,
    NODE_EXPR,
    NODE_FIELD,
    NODE_FOR,
    NODE_FUNC,
    NODE_GENERIC,
    NODE_GENERIC_ASSOC,
    NODE_GOTO,
    NODE_HAS_ATTRIBUTE,
    NODE_IDENT,
    NODE_IF,
    NODE_INDEX,
    NODE_INIT,
    NODE_LABEL,
    NODE_LABEL_ADDR,
    NODE_LABEL_DECL,
    NODE_NUMBER,
    NODE_OFFSETOF,
    NODE_PARAM,
    NODE_POSTFIX,
    NODE_RANGE,
    NODE_RETURN,
    NODE_STATIC_ASSERT,
    NODE_STMT_EXPR,
    NODE_STRING,
    NODE_STRUCT,
    NODE_SWITCH,
    NODE_TYPE,
    NODE_TYPES_COMPATIBLE,
    NODE_TYPEDEF,
    NODE_UNARY,
    NODE_UNION,
    NODE_UNIT,
    NODE_VA_ARG,
    NODE_VAR,
    NODE_WHILE
};

struct node {
    enum node_kind kind;
    int value_known;    /* enumerator, an array's size or a bit-field's width: 1 once the semantic phase
                           knows its value; 0 if it can't yet, or the size is no constant */
    struct type *type;  /* var, func, param, typedef, type, cast, compound; NULL for the rest */
    struct token tok;   /* name, number or operator; break, continue, case, default: the keyword;
                           call: its (; index: its [; cast, compound: its (; va_arg, offsetof: the
                           keyword; cond: its ?; return: the keyword; init: its { */
    struct node *lhs;
    struct node *rhs;
    struct node *next;  /* next node in the same list */
    struct node *decl;  /* ident: the node that declares the name, or NULL; goto: its label */
    union {
        struct node *els;   /* if, conditional expression or __builtin_choose_expr: the third child */
        struct node *def;   /* type, cast, compound, va_arg, offsetof, param: the body written in the type;
                               decl: what a for header declares that is no object */
    };
    struct type *etype; /* an expression: its type, which the semantic phase sets, or NULL until it does
                           (see ROADMAP.md, "Expression type design") */
    unsigned long long value;   /* enumerator: its value, of its type; array size, bit-field width: its value;
                           tag of a struct or union: its size, in bytes; field: its offset in its
                           struct or union, in bits; if value_known */

    /*
     * Only a declaration, a tag, a type name, an asm statement, and an empty
     * statement and a label, which may have attributes, have these: var, func,
     * param, typedef, field, enumerator, struct, union, enum, type, asm, empty
     * and label (see has_declaration_part in ast.c). A node of any other kind
     * is allocated without them, and must never use them.
     */
    struct {
        struct token storage;   /* var, func, param: the storage-class keyword, e.g. static; len 0 if none */
        int is_inline;          /* var, func, param, typedef: 1 if the specifiers had inline (C99) */
        int complete;           /* first node of a tag: 1 once the walk reaches the closing brace */
        struct node *redeclares;    /* var, func, typedef, param, enumerator: an earlier declaration of
                                       the same name in the same scope, or NULL */
        union {
            struct node *latest;    /* func at file scope: the last declaration, linked back by redeclares */
            struct node *tag_body;  /* first node of a tag: its definition once the walk reaches the body */
        };
        struct node *outer; /* var, func in a block: the declaration with linkage of the same name in scope
                               further out, which it means if it has linkage itself (C99 6.2.2), or NULL */
        int enum_integer;   /* enum, the node of its tag: its integer type, a type_kind, once its body is
                               checked; until then 0, TY_VOID, which is taken as unsigned int */
        int static_storage; /* var: 1 once the semantic phase has seen that it lives as long as the program,
                               declared at file scope, static or extern (C99 6.2.4); __func__'s from the
                               parser */
        int file_scope;     /* var, func: 1 once the semantic phase has seen it declared at file scope */
        int is_func_name;   /* var: 1 for __func__, and GNU C's __FUNCTION__ and __PRETTY_FUNCTION__, which
                               the parser declares for a function's body (C99 6.4.2.2) */
        struct node *attrs; /* var, func, param, typedef, field, enumerator, type: the attribute nodes written for it
                               (GNU C), in source order, or NULL */
        int has_body;       /* struct, union, enum: 1 if it has a body, even one with no members (GNU C) */
        int pack;           /* struct, union with a body: the #pragma pack in effect at it, the most a
                               member is aligned to, or 0 (see pragma_pack in pp.c) */
        int aligned;        /* typedef: the alignment GNU C's aligned attribute gives it, once the semantic
                               phase has seen it, or 0; -1 if its value isn't known; field: the one its
                               aligned asks for, the same, until it is laid out; tag of a struct or
                               union, field: its alignment, if value_known (see lay_out in sema.c) */
        int transparent;    /* union, the first of its tag: 1 once the semantic phase has seen GNU C's
                               transparent_union on it or on a typedef of it */
        int asm_quals;      /* asm: any of ASM_VOLATILE, ASM_INLINE and ASM_GOTO, or 0 */
        struct node *asm_label;     /* var, func, typedef: the name asm ("y") gives it for the assembler,
                                       a string, or NULL (GNU C) */
    };
};

/* The qualifiers of an asm statement, as flags (GNU C). */
enum {
    ASM_VOLATILE = 1,
    ASM_INLINE = 2,
    ASM_GOTO = 4        /* asm goto, which may jump to the labels it lists */
};

struct node *new_node(enum node_kind kind);
struct node *new_leaf(enum node_kind kind, struct token tok);
struct node *new_op(enum node_kind kind, struct token op, struct node *lhs, struct node *rhs);
void dump_ast(const struct node *n);
void format_value(unsigned long long v, int is_signed, char *buf);

#endif
