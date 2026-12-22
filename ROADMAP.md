# Roadmap

chk grows in baby steps (see AGENTS.md): one feature per commit, each commit with a corpus test.
This file lists the finished phases and the planned ones. A planned phase gets split into numbered
steps once we start it; the steps sketched below are a starting point, not a contract.

## Done

- **Phase 1, steps 1–4: baby steps.**
  - skeleton and corpus runner
  - EOF token
  - whitespace, with line and column tracking
  - comments
- **Phase 2, steps 5–9: declarations and functions.**
  - identifiers, keywords, global `int x;`
  - empty functions, `void`, `(void)`
  - `return` with integer constants, statement lists
- **Phase 3, steps 10–15: expressions.** One precedence level per step:
  `+ -`, `* / %`, parentheses, unary `- + ! ~`, relational and equality operators, `&& ||`.
- **Phase 4, steps 16–21: variables and control flow.**
  - local declarations (only before statements, as C89 requires; mixed since step 90)
  - identifiers in expressions, assignment with an lvalue check
  - expression statements and blocks
  - `if`/`else`, `while`, `do`/`while`, `for`, `break`/`continue`
- **Phase 5, steps 22–25: functions.**
  - parameters, calls, prototypes
  - err tests check the expected message
- **Phase 6, steps 26a–28b: AST.** `chk --dump-ast` prints the tree; golden tests in `tests/ast`.
  - plumbing: `ast.h`, `ast.c`, the `unit` node, and the runner
  - external declarations: `var`, `func`, `param`, with the type specifier in each node
  - expression functions return nodes; `is_lvalue(node)` replaced the lvalue flag
  - statements, local declarations and the expression dump, then `if`, `while`, `do` and `for`
- **Phase 7, steps 29–34: the remaining expression operators.** Every C89 operator except the
  ones that need types: unary `&` and `*` (pointers), casts and `sizeof`.
  - bitwise `& ^ |`, shifts `<< >>`, conditional `?:` (a `cond` node), comma
  - `++`/`--`, prefix (`unary`) and postfix (`postfix`), with an lvalue check
  - compound assignment `+=` … `>>=`, as `assign` nodes with the operator in `tok`
- **Phase 8, steps 35–40b: more types and literals.**
  - `char`, `short`, `long`, `signed`, `unsigned` and their C89 combinations, as an `enum type_kind`
  - hex and octal constants, integer suffixes, all dumped as written
  - character constants and string literals with every escape; adjacent strings are kept as pieces
    of one `string` node
  - refactors and tooling: node constructors in ast.c, the runner prints with `printf`
- **Phase 9, steps 41a–43: pointers.**
  - `struct type` in `type.c`, with `TY_PTR` and a `base`; the dump spells types the C way: `int **pp`
  - `*` in declarators, for variables, parameters and return types
  - unary `*` (an lvalue) and unary `&` (needs one)
  - several declarators per declaration, each a `var` node with its own stars: `int *a, b;`
- **Phase 10, steps 44–48: typedef and scopes.** The parser resolves typedef names with a table
  of declared names (see "Typedef design" below).
  - `typedef` at file scope, then in blocks, where the name is forgotten at the `}`
  - ordinary names (variables, parameters) hide a typedef name from an outer scope
  - parameters have a scope of their own, from the `(` to the end of the body or the prototype
  - several declarators per typedef: `typedef int T, *P;`
- **Phase 11, steps 49–51b: casts and sizeof.** The first constructs that need the typedef table.
  - `sizeof expr`, a unary operator; `sizeof (type-name)` with a `type` node as its operand
  - `type-name`: type specifiers and stars, with no name to declare: `int *`, `T`
  - cast expressions, as `cast` nodes: `(T) - 1` is a cast, `(x) - 1` a subtraction
  - the prefix operators except `++`/`--` take a cast as operand: `-(int) x`
  - with one token of lookahead, the `(` is consumed before the next token tells a type from an
    expression, so the postfix operators got a function of their own (step 50a)
- **Phase 12, steps 52a–57: arrays and full declarators.** One declarator function for
  variables, typedefs, type names and parameters (see "Declarator design" below).
  - array declarators, with sizes printed back as C in the dump; subscripts `a[i]`, an lvalue
  - parenthesized declarators, `int (*p)[3]`, read on top of a placeholder type
  - function declarators anywhere, as a `TY_FUNC` type: `int (*fp)(void)`, `int x, f(void);`,
    prototypes in a block
  - abstract declarators in type names, `(int (*)(void)) 0`, and full declarators for parameters,
    `char *argv[]`
- **Phase 13, steps 58–61: floating types and constants** (see "Floating design" below).
  - `float`, `double` and `long double`: the keywords, the types and the specifier sets
  - floating constants with a fraction, `1.5`, `1.`, `.5`, as a token kind of their own
  - exponents, `1e10`, `1.5e-3`; suffixes, `1.5f`, `2e3L`
- **Phase 14, steps 62–64: type qualifiers** (see "Qualifier design" below).
  - `const` and `volatile` among the type specifiers, in any position: `unsigned const long`
  - qualifiers after a `*` belong to that pointer: `char *const p`, also in abstract declarators
  - qualifiers on typedef names, before or after: `const T`, `T const`; with `typedef int *P;`,
    `const P p` is `int *const p`, and a qualified array typedef qualifies its elements
- **Phase 15, steps 65–69: switch, case, default and goto** (see "Statement label design" below).
  - `switch`, built like `while`
  - `case` and `default` labels, each holding the next statement; a case value is a
    constant-expression
  - `goto`, with the label's name
  - labeled statements, recognized with a second token of lookahead, `peek(p)`
  - typedef names as labels
- **Phase 16, steps 70–78: structs, unions and enums** (see "Struct, union and enum design" below).
  - `struct S` as a type, and `struct S;`, a declaration with no declarator
  - struct bodies, as `struct` nodes with `field` nodes; untagged and nested structs
  - `union`, and `enum` with its enumerators, all read by one specifier function
  - the `.` and `->` operators, as `dot` and `arrow` nodes
  - bit-fields, named and unnamed
  - enumerators as ordinary names, which can hide a typedef name
- **Phase 17, steps 79–83: initializers** (see "Initializer design" below).
  - a function can't be initialized, which also fixed an initializer replacing its parameters
  - initializers on globals, read by the same `parse_init_declarator` as locals
  - brace lists, as `init` nodes, nested and with a trailing comma
  - designators rejected as C99, then accepted in step 84 (see "C99 design")
- **Phase 18, steps 85–87: storage classes** (see "Storage class design" below).
  - `extern`, `static`, `auto` and `register` among the specifiers, in any position, at most one
  - the `storage` field, on `var`, `func` and `param` nodes, and in the dump
  - storage classes on parameters
  - `typedef` as a storage class: `int typedef T;`, and the end of `parse_typedef_declaration`
- **Phase 19, steps 84 and 88–101: C99** (see "C99 design" below).
  - the C89-only checks dropped: designators, `//` comments, `long long`, declarations mixed with
    statements and in a `for` header, a trailing comma in an enum, a repeated qualifier, and
    hexadecimal floating constants
  - the new features: `inline`, `restrict`, `_Bool`, compound literals, `static`, qualifiers and
    `[*]` in array parameters, and `_Complex`
- **Step 102: varargs**, `...` at the end of a parameter list, a step of its own.
- **Phase 20, steps 103–131: the preprocessor** (see "Preprocessor design" below).
  - the scanner: line splicing, start-of-line and space flags, header names, the file of a token
  - `pp.c` between the scanner and the parser, and `chk -E` with golden tests in `tests/pp`
  - macros: `#define` and `#undef`, object-like and function-like, `#`, `##`, variadic macros
  - conditionals: `#ifdef`, `#ifndef`, `#if`, `#elif`, `#else`, `#endif`, `defined`, and the
    evaluator for `#if`, signed and unsigned
  - files: `#include "file"` and `#include <file>`, `-I` options, and `#line`
  - the predefined macros, `__FILE__`, `__LINE__`, `__STDC__`, `__STDC_HOSTED__`,
    `__STDC_VERSION__`, `__DATE__` and `__TIME__`; `#error`, `#pragma` and `_Pragma`
- **Step 132: wide literals**, `L'x'` and `L"..."` (C89 6.1.3.4 and 6.1.4), found missing while
  testing `_Pragma`: an `L` right before a quote is part of the token, not a name.
- **Phase 21, steps 133–139: system headers** (see "System headers design" below). chk checks a
  program that includes the C library's headers, and its own source files: `make selfcheck`.
  - the target's predefined macros, as the compiler that built chk has them, and `tests/target`
  - `#include_next`, and a second test directory, `tests/include/next`
  - GCC's `__builtin_va_list`, `__builtin_va_arg` and `__builtin_offsetof`
  - GCC's `__extension__`, and anonymous struct and union members (C11)

## AST design

- **One generic node struct:** `kind`, `type` (a `struct type *`, see `type.h`), `tok` (the name,
  number or operator), child pointers, and `next` for lists. The struct gets a new field only
  when a step needs it.
  - Lists hang off the first child and are chained through `next`.
  - Fields are reused per kind. For example, `if` uses `lhs` for the condition, `rhs` for the
    "then" branch and `els` for the "else" branch. The table in `ast.h` lists every kind.
  - A part that may be missing but whose position matters, such as the three parts of a `for`
    header, is an `empty` node rather than NULL, so the dump shows which part is missing.
- **Nodes are never freed:** chk parses one file and exits. `new_node()` exits if it runs out of memory.
- **`chk --dump-ast file.c` prints an indented tree**, one node per line: the kind, then the type
  and the name if the node has them. Children are indented by 2 spaces:

  ```
  unit
    func int main
      block
        return
          binary +
            number 1
            binary *
              number 2
              number 3
  ```
- **Golden tests:** `tests/ast/NAME.c` and `tests/ast/NAME.expected`. The runner compares the dump
  with the expected file using `diff`.

## Type design

**Design: a type is an enum, not a token.** `unsigned long` is two tokens, and so is `long
unsigned`, which means the same type. Step 36 replaces the node's `type` token with an
`enum type_kind` (`TY_NONE`, `TY_VOID`, `TY_CHAR`, …, `TY_ULONG`), and the dump prints its canonical
name. `TY_NONE` is 0, so a node without a type (`calloc` zeroes it) prints none. When pointers
arrive, the enum becomes the base of a real type.

The parser checks which specifiers may be combined, because C89 lists the valid sets in the
grammar's constraints: `short long` and `unsigned void` are errors, while `long unsigned int` is
fine. Each specifier is counted, and the counts are matched against the valid sets.

**Pointers (step 41).** A type is a `struct type` (`type.h`): a `kind`, and for `TY_PTR` a `base`,
the type pointed to. `type_basic()` shares one static type per basic kind; `pointer_to()`
allocates. A node's `type` is NULL when it has none. The stars belong to each declarator, not to
the specifiers, so `int *a, b;` declares one pointer and one `int`.

## Typedef design

**Design decision: typedef names are resolved by the parser, not the scanner.**

The scanner keeps returning `TOK_IDENT` for every name. The parser keeps a small table of declared
names, organised in scopes, and asks it at the moment it makes a decision, e.g. in
`is_type_specifier()`. This avoids the classic "lexer hack", where the scanner sorts identifiers
into names and type names as it reads them. That approach can misclassify the lookahead token when
a scope opens or closes. For example, the `T` after a `}` gets scanned before the block's scope is
closed. The table is bookkeeping that the grammar needs, not semantic checking: it rejects nothing
by itself. Later it grows into the semantic phase's symbol table.

Rules the table has to follow:

- Record **every** name declared in a scope, with a flag for "typedef" or "ordinary". A variable can
  hide a typedef from an outer scope, as in `typedef int T; void f(void) { int T; T = 1; }`.
- A scope opens at `{` and for a function's parameters, and closes at `}`.
- Look names up from the innermost scope outwards.
- Register a name as soon as its declarator has been parsed, not at the `;`.

## Declarator design

C89's declarators nest:

```
declarator:
    pointer? direct-declarator
direct-declarator:
    identifier
    '(' declarator ')'
    direct-declarator '[' constant-expression? ']'
    direct-declarator '(' parameter-list? ')'
abstract-declarator:
    pointer ('(' abstract-declarator ')')? declarator-suffixes
```

Design:

- **An array is a type:** `TY_ARRAY`, with a `base` (the element type) and a `size`: the size
  expression as a node, or NULL for `[]`. The parser doesn't evaluate the size. Checking that it is
  a constant is semantic work. `type.h` only needs `struct node` declared.
- **A declarator is read inside out.** In `int (*p)[3]`, the `[3]` after the `)` applies first and
  the `*` inside last: p is a pointer to an array of 3 ints. The parser reads the inner declarator
  against a placeholder type, then the suffixes after the `)`, and finally points the link that held
  the placeholder at the type the suffixes built. This needs no backtracking and keeps one token of
  lookahead.
- **One declarator function serves every use** (`parse_declarator_type`), told whether the name is
  required (variables, typedefs), forbidden (type names: `int (*)[3]`), or optional (parameters).
  Without a name, a `(` followed by a type or a `)` starts a parameter list, not a nested
  declarator: `int (int)` is a function type, `int (*)` a pointer.
- **The dump keeps spelling types the C way**, inside out: `var int (*p)[3]`,
  `param char *argv[]`. Array sizes are printed back as C, with parentheses around every operand
  that is not a single token.
- **A declarator of function type makes a `func` node**, wherever it appears. The node keeps the
  return type and the parameters, so its dump line reads as the return type declared with the
  function's name: `func int (*k)(int)` is a function k returning a pointer to a function.
- **A parameter list is a scope** that closes at its `)`. A function definition declares the
  parameters again for its body.

## Floating design

- **Three new types:** `TY_FLOAT`, `TY_DOUBLE` and `TY_LDOUBLE`, from the keywords `float` and
  `double`. The valid specifier sets are `float`, `double` and `long double`, so `float` and
  `double` get their own fields in the specifier sum, and `long float`, `short double` and
  `unsigned double` are errors. The basic kinds all come before `TY_PTR`, which sizes
  `type_basic`'s table.
- **A floating constant is a token kind of its own**, `TOK_FLOATCONST`; `TOK_NUMBER` stays the
  integer constant. The parser makes a `number` node for both, dumped as written, suffix included.
  The token kind in the node's `tok` tells them apart for the semantic phase.
- **The scanner knows only after the digits.** A `.` or an exponent after them makes the constant
  floating. So `08` is a bad octal constant, but `08.5` and `08e1` are fine: the octal check waits
  until the end of the digits. A `.` followed by a digit starts a constant too: `.5`.
- **Each kind has its own suffix scanner.** An integer takes `u` and `l` (or `ll`, since step 89),
  one of each; a floating constant at most one `f` or `l`. Anything else after the number is
  reported whole, e.g. `invalid suffix "u" on floating constant` for `1.5u`.
- **Hexadecimal floating constants are C99.** `0x1.5` was rejected: it scanned as `0x1` and then
  `.5`. Step 94 reads them instead: see "C99 design".

## Qualifier design

- **A qualifier is a flag on a type**, not a type of its own: `struct type` gets a `quals` field,
  `Q_CONST | Q_VOLATILE`. `qualified(t, quals)` returns a copy of `t` with the flags added. It never
  changes `t` itself, because a basic type is one shared static and a typedef's type is shared by
  every use of the name.
- **Qualifiers in the specifiers are collected apart from the specifier sum.** They combine with
  any type and may come in any position, `const int` or `int const`, so the parser gathers them in
  their own mask and qualifies the type once the specifiers end. In C89 the same qualifier may not
  appear twice in one list, so `const const int` was an error. Step 93 dropped it: C99 allows the
  repeat.
- **Qualifiers after a `*` belong to that pointer:**
  ```
  pointer:
      '*' type-qualifier* pointer?
  ```
  `const char *p` is a pointer to const char; `char *const p` is a const pointer to char.
- **A qualified typedef name qualifies the type the name stands for:** with `typedef int *P;`,
  `const P p` is `int *const p`, not `const int *p`. A qualified array type qualifies its elements
  instead (C89 6.5.3), so `qualified` goes down to the element type.
- **The dump spells qualifiers where C puts them:** before the basic type and after a star,
  `const char *volatile *pp`. A typedef name is printed resolved, as always.
- **What stays for the semantic phase:** assigning to a const object (`is_lvalue` stays a grammar
  check).

## Statement label design

```
statement:
    ...
    'switch' '(' expression ')' statement
    'case' constant-expression ':' statement
    'default' ':' statement
    'goto' identifier ';'
    identifier ':' statement
```

- **Four new keywords:** `case`, `default`, `goto` and `switch`, in the three places a keyword goes.
- **A `case` or `default` label is a statement that holds the next one**, as the grammar says:
  `case` (lhs: the value; rhs: the statement), `default` (lhs: the statement). `case 1: case 2: x;`
  is a `case` inside a `case`, and the dump shows the nesting. A `switch` node is like a `while`:
  lhs is the expression, rhs the body.
- **A case value is a constant-expression**, a conditional expression as in an array size: no
  assignment and no comma. The parser doesn't evaluate it; that it is constant, and that no two
  values in a switch are the same, is semantic work.
- **A label needs a second token of lookahead.** At the start of a statement, `x` could begin an
  expression (`x = 1;`) or a label (`x: ...`); only the token after it decides. Parsing an
  expression and then checking for a lone `ident` before a `:` would take `(x): ;` for a label,
  so instead the parser gets `peek(p)`: it scans the next token from a copy of the scanner, which
  is a small struct, and leaves the real one where it was. The rest of the parser keeps one token
  of lookahead. `peek` came with labels, its first use: on its own it would have been an unused
  function, which `-Wall` warns about.
- **Labels are a name space of their own**, with function scope: a label never hides a typedef
  name or a variable, so labels stay out of the typedef table. A typedef name can be a label too:
  `T: ;`. A typedef name followed by `:` begins a statement, not a declaration
  (`is_declaration_start`), so a label also ends a block's declarations.
- **`goto` is a `goto` node** with the label's name in `tok`; a label is a `label` node with the
  name in `tok` and the statement in lhs.
- **What stays for the semantic phase:** `case` and `default` outside a switch (like `break`
  outside a loop), two `default`s in one switch, a duplicate label, and a `goto` to a label that
  doesn't exist.

## Struct, union and enum design

The grammar, from C89 6.5.2.1 and 6.5.2.2:

```
struct-or-union-specifier:
    ('struct' | 'union') identifier? '{' struct-declaration+ '}'
    ('struct' | 'union') identifier
struct-declaration:
    type-specifiers struct-declarator (',' struct-declarator)* ';'
struct-declarator:
    declarator
    declarator? ':' constant-expression
enum-specifier:
    'enum' identifier? '{' enumerator (',' enumerator)* '}'
    'enum' identifier
enumerator:
    identifier ('=' constant-expression)?
postfix-expression:
    ...
    postfix-expression '.' identifier
    postfix-expression '->' identifier
```

- **A struct, union or enum specifier is a whole set by itself**, like a typedef name: no type
  specifier may come with it, only qualifiers. `const struct S s` is fine, `unsigned struct S`
  is an error. After it, a name is the declarator's: in `struct S T;`, T is declared even if it
  is a typedef name.
- **Three new type kinds:** `TY_STRUCT`, `TY_UNION` and `TY_ENUM`, made by `tagged_type()`, each
  with the tag's name as a token (length 0 when there is none). The type doesn't keep the members:
  nothing reads them yet, and the node of the body holds them. The semantic phase will add them to
  the type. The dump spells the type as C does, `struct S *p`, and an untagged one as
  `struct (anonymous)`.
- **The parser didn't resolve tags at first.** Each `struct S` made a type with the name S, and
  tags stayed out of the name table, since they don't change the grammar. Step 153a links each
  one to its tag, in the parser's table: see "Tag design".
- **A specifier with a body becomes a node of its own** in the tree: `struct`, `union` or `enum`,
  with the tag in `tok` and the members (`field` nodes) or enumerators (`enumerator` nodes) as
  children. `parse_type_specifiers` hands it out through `def`, and it comes before the
  declarators' nodes, so `struct S { int x; } a;` dumps as a `struct S` node with its fields, then
  `var struct S a`. A struct defined inside a struct comes before the field that uses it. In a
  type name or a parameter, `sizeof (struct S { int x; })`, the body is the `def` of the node
  whose type it is, and the dump shows it as that node's first child (step 153b).
- **One specifier function reads all three** (`parse_tag_specifier`): keyword, optional tag,
  optional body. Only the body differs, read by `parse_struct_body` or `parse_enum_body`.
- **A declaration needs no declarator when it has a struct, union or enum specifier:**
  `struct S;`, `struct S { int x; };`, `enum { A };`. Such a declaration makes the node of its
  body, or, for `struct S;`, a node with only the tag. Without one, `int;` stays an error. (C89
  makes both a constraint, but only the tagged ones declare anything.) A typedef still needs a
  name.
- **A member is a `field` node:** the type, the name, and for a bit-field the width as lhs. A
  bit-field may have no name, `int : 0;`. Member names are a name space per struct, so they stay
  out of the name table: in `struct { T T; }` the first T is a type and the second the member.
- **An enumerator is an ordinary name.** It goes in the name table, so it can hide a typedef name:
  after `enum { T };` in a block, `T * x;` is a multiplication. Its scope begins after its value
  (C89 6.1.2.1): in `enum { T = sizeof (T) }`, the second T is still the type. The value, when
  there is one, is a constant-expression and is kept as written.
- **Member access is two postfix operators**, `.` and `->`, as `dot` and `arrow` nodes: the member
  name in `tok`, the operand in lhs. `p->x` is always an lvalue; `s.x` is one when `s` is.
- **Errors the grammar catches:** a struct with no members, `struct S {}` (C89 needs at least
  one), and an enum with no enumerators, `enum { }`. A trailing comma after the last enumerator,
  `enum { A, }`, was an error too, until step 92: C99 allows it.
- **What stays for the semantic phase:** tags (see above), duplicate members, a member of function
  type, a bit-field's type and width, an enumerator value that isn't constant, and a `.` or `->` on
  something that isn't a struct or a pointer to one. Also two declarations that parse but declare
  nothing usable: `struct { int x; };`, with no tag and no declarator, and `enum E;`, since C89 has
  no incomplete enums.
- **Lvalues the grammar can't judge:** `is_lvalue` looks only at a node's shape, so these parse
  and wait for the semantic phase, which knows types and what each name is:
  - assigning to an enumerator, `RED = 1;`: it is a constant, not an object, but its node is an
    `ident` like a variable's (the name table records only typedef or ordinary)
  - taking the address of a bit-field, `&s.b`
  - assigning to an array member, `s.a = t.a;`, or to a member of a const struct, `cs.x = 1;`
  - indexing an array member of a struct that isn't an lvalue, `f().a[0] = 1;`: C89 lets only
    an lvalue array become a pointer

## Initializer design

The grammar, from C89 6.5.7:

```
init-declarator:
    declarator ('=' initializer)?
initializer:
    assignment-expression
    '{' initializer (',' initializer)* ','? '}'
```

- **Globals use `parse_init_declarator` too**, for every declarator, the first included: a
  function's body is looked for after it, and a function's `=` is reported before that. The check
  that a function in a block has no body moved to `parse_declaration`, after its declarator loop.
- **A function can't be initialized:** `int f(void) = 1;` is an error. C89 makes it a constraint,
  but the parser has to decide it: a `func` node keeps its parameters in lhs, where a `var` keeps
  its initializer. Before step 79, in a block, the initializer silently replaced the parameters in
  the tree.
- **An initializer is an assignment-expression**, not an expression: the comma separates
  declarators, so `int x = 1, y;` declares two names, as it already does in a block.
- **A brace list is an `init` node** made by `parse_initializer`, with the initializers as a list
  in lhs; each one is an expression or another `init` node, so nesting shows in the dump. The
  parser doesn't match braces to the shape of the type: `int x = { 1 };` is valid C89 and
  `int a[2] = { { 1 } };` parses too.
- **A trailing comma is C89**, while an enum got one only in C99: `{ 1, 2, }` is fine, and the dump
  doesn't show it. An empty list, `{ }`, is an error (GNU C allows it, C23 too).
- **Designators are C99.** `{ .x = 1 }` and `{ [0] = 1 }` are errors, with a message that says
  so, as `long long` has: `designated initializers are not C89`. Neither `.` nor `[` can start an
  expression (`.5` is one number token), so either one at the start of a list item is a
  designator. Step 84 dropped this check and reads designators instead: see "C99 design".
- **Typedefs and parameters take no initializer**, and need no new check: neither reads a `=`, so
  `typedef int T = 1;` already fails with `expected ';', found '='`.
- **What stays for the semantic phase:** a global's initializer must be constant, as must every
  initializer of an aggregate; too many initializers for an array or struct; braces that don't
  fit the type.

## Storage class design

The grammar, from C89 6.5 and 6.5.1:

```
declaration-specifiers:
    (storage-class-specifier | type-specifier | type-qualifier)+
storage-class-specifier: one of
    'typedef' 'extern' 'static' 'auto' 'register'
```

- **A storage class is a specifier like the others**, in any position: `static int x`,
  `int static x`, `const static int x`. (C89 calls a storage class that isn't first an obsolescent
  feature, but it is valid.) `parse_type_specifiers` collects it the way it collects qualifiers,
  apart from the type, and only where the caller allows one: declarations and parameters do;
  type names and struct members don't, and there a storage class doesn't start a type, so
  `sizeof (static int)` reads an expression and fails with `expected expression, found 'static'`.
- **At most one per declaration** (C89 6.5.1): `static extern int x;` is an error,
  `multiple storage classes in declaration specifiers`, as `const const` is.
- **The storage class is a field of the node**, `storage` in `struct node`: the keyword's token,
  of length 0 when there is none, so no new enum is needed. It is set on `var`, `func` and `param`
  nodes, and the dump puts it before the type, where C does: `var static int x`,
  `func extern int f`, `param register int n`, also inside a function type,
  `int (*f)(register int)`. A `(` in an unnamed declarator starts a parameter list when a storage
  class follows it, as when a type does (`is_parameter_start`).
- **`typedef` joins them.** It is a storage class in the grammar, which is why `int typedef T;` is
  valid C89. `parse_typedef_declaration`, which wanted `typedef` first, became
  `parse_typedef_declarators`: once the specifiers show a `typedef`, the rest makes `typedef`
  nodes, takes no initializer and no body, and declares typedef names. `typedef static int T;` is
  the "multiple storage classes" error. A typedef node keeps no storage class: its kind says it.
- **What stays for the semantic phase:** `auto` or `register` at file scope; a storage class other
  than `register` on a parameter, `typedef` included; `extern` with an initializer in a block; a
  `static` function declared in a block; taking the address of a `register` variable; a name
  declared `extern` and then `static`, `extern int s; static int s;` (the other order is valid:
  a later `extern` takes the linkage of the earlier `static`).

## C99 design

chk started as a C89 frontend, and the goal grew: it parses C99 now, and newer standards may
follow. C89 stays the base the phases above built, and each C99 feature was added the same way,
in baby steps.

- **One language, no `-std` option.** For the grammar, C99 only adds to C89. What it took away is
  implicit int, which chk never accepted, and implicit function declarations, a semantic check. So
  chk accepts the union, and each check that only C89 makes was dropped when its feature came.
  An option to pick a standard can come later, if the semantic phase ever needs one.
- **First the C89-only checks** (steps 84, 88–94), each dropped with its C99 feature; then the
  features with nothing to drop (steps 95–101). chk no longer rejects anything only because C89
  does. Variable length arrays needed no grammar: an array size was already any expression.

The steps:

- **Step 84: designated initializers** (C99 6.7.8), in place of step 83's error. An item of a
  brace list may start with a designation, `designator+ '='`: `{ .x = 1 }`, `{ [2] = 3 }`, or a
  chain, `{ .a[1].b = 4 }`. A `designation` node holds the designators (lhs) and the initializer
  (rhs); a `designator` has the member's name in `tok`, or the index, a constant-expression, in
  lhs. Matching them to the type, and what a plain item after a designated one is for, are for
  the semantic phase.
- **Step 88: `//` comments**, in the scanner. They run to the end of the line, or of the input.
  They change the meaning of some C89 code: `a //* c */ b` was `a / b`, and is now `a` and a
  comment. Inside a string or a `/* */` comment, `//` is text.
- **Step 89: `long long`** and `unsigned long long`, two new type kinds, `TY_LLONG` and
  `TY_ULLONG`: the specifier sum already counted two `long`s apart, so only the valid sets were
  new. The `ll` and `LL` suffixes, before or after `u`; `lL` is invalid, as C99 says.
- **Step 90: declarations mixed with statements.** A block reads a declaration or a statement at
  each item and keeps one list, in source order. A declaration is still no statement: where one is
  required, after a label or as the body of an `if` or a loop, a declaration is the error
  `expected a statement, found a declaration`. So `out: int x;` stays an error (C23 allows it),
  and `if (c) T * x;`, with `T` a type, is no longer misread as a multiplication.
- **Step 91: a declaration in a `for` header**, `for (int i = 0; ...)`. Its nodes go in a `decl`
  node, in the slot of the first part, since a declaration can make several. The header is a
  scope, and the body is inside it.
- **Step 92: a trailing comma after the last enumerator**, `enum { A, B, }`. One enumerator is
  still needed.
- **Step 93: a repeated qualifier**, `const const int`, is the same as one.
- **Step 94: hexadecimal floating constants**, `0x1.8p3`, `0x.8p-1f`. The `p` exponent, a power
  of 2 in decimal digits, is required, so `0x1.8` is `hex floating constant has no exponent`: the
  `f` in `0x1.f` could be a digit or a suffix otherwise.
- **Step 95: `inline`**, a function specifier (C99 6.7.4), read among the specifiers in any
  position and where a storage class may be, so not in a type name. It can join a storage class,
  `static inline`, so the node has a flag of its own, `is_inline`; the dump prints it after the
  storage class, `func static inline int f`, also in a function type.
- **Step 96: `restrict`**, a third qualifier, `Q_RESTRICT`: it goes wherever `const` does, so
  `qualifier_flag` was the only parser change. The dump prints the qualifiers in one order,
  `const volatile restrict`.
- **Step 97: `_Bool`**, `TY_BOOL`, a specifier that takes no other, as `void` is: `unsigned _Bool`
  is an invalid combination.
- **Step 98: compound literals**, `(struct P) { 1, 2 }` (C99 6.5.2.5): a `compound` node with the
  type and the `init` list. Three places read a `(` before they know what follows, and each now
  looks for a `{` after `(` type-name `)`: the cast, `sizeof`, where `sizeof (int) { 1 }` is the
  size of a literal, and a primary expression, for `++(int) { 1 }`, since `++` takes no cast.
  Postfix operators may follow, `(int[]) { 1, 2 }[0]`, and a literal is an lvalue, an object.
  `print_expr` learned brace lists and designators, for a literal in an array size.
- **Step 99** fixed an older bug found along the way: a `.` or `->` in an array size was printed
  as its member name alone.
- **Step 100: array parameters**, `int a[static 3]`, `int a[const 3]`, `int a[*]` (C99 6.7.5.2):
  `static` and qualifiers in the brackets, in either order, and `[*]` when a `]` follows the
  `*`. `static` needs a size. Three fields on the array type keep them, and `qualified()` now
  copies an array type whole, so they survive a qualified typedef. They parse on any array, as
  the grammar allows; that only a parameter's outermost array may have them is semantic.
- **Step 101: `_Complex`**, with `float`, `double` and `long double`, three new type kinds. The
  set check after each specifier relied on every part of a valid set being valid, and `_Complex`
  breaks it: `_Complex` and `long _Complex` name no type yet, but `_Complex double` does. So
  `is_incomplete_set` lets those two wait for the end of the specifiers, where one left
  incomplete is `'_Complex' needs 'float', 'double' or 'long double'`.

`__func__` and flexible array members, `struct S { int n; int a[]; };`, parsed already: the one is
a name, the other a member of array type with no size. What C99 asks of them is semantic (see
"Semantic phase").

## Preprocessor design

chk reads C source as written, with its directives and macros (C99 6.10), so that a program and
its own headers can be checked without running `cpp` first.

- **A layer between the scanner and the parser**, in `pp.c`, not inside the scanner: macro
  expansion works on tokens, not on characters. The preprocessor takes tokens from the scanner
  and gives the parser the tokens of the program through `pp_next_token`, so the parser hardly
  changed: its `peek()` keeps the next token instead of copying the scanner.
- **The scanner knows what the preprocessor needs:**
  - a backslash at the end of a line joins it to the next (C99 5.1.1.2, phase 2), anywhere,
    even inside a name or a string
  - each token knows whether it starts a line, since a directive is a `#` that starts one and
    ends where the next line starts, and whether a space came before it, since
    `#define f(x)` is a function-like macro and `#define f (x)` an object-like one
  - a header name, `<stdio.h>`, is one token after `#include`: `next_header_name`
  - each token knows its file, for errors and `__FILE__` in an included file
- **Macros are expanded once inside themselves.** A macro's name in its own expansion is not
  expanded again, so `#define x x + 1` ends, and that name stays unexpanded for good, as C
  requires (C99 6.10.3.4).
- **New text, made by `#` and `##`, is scanned from a buffer of its own:** the scanner reads a
  string as well as a file.
- **`#if` computes a value**, the first time chk evaluates anything: integer constant expressions
  on the tokens of the line, after `defined` and macro expansion, with any name left over as 0.
  It is in `long long` and `unsigned long long`, C99's `intmax_t` on every target (step 299).
- **A stack of files.** `#include` saves the scanner and starts one on the new file; its end goes
  back. An if-section must end in the file it starts in. A `"file"` is looked for next to the
  including file, then in the `-I` directories; a `<file>` only in those. `#line` renames a file
  for `__FILE__` and errors, but `#include` still looks next to its real path.
- **A guarded header is read once** (step 303). A header that is all one if-section,
  `#ifndef X` ... `#endif`, with only whitespace and comments outside it, adds nothing while `X`
  is defined: a later `#include` of it is passed over, and the file isn't read again, as GCC and
  Clang do. A token or a directive outside the section, or an `#elif` or `#else` at its level,
  makes the header an ordinary one. Of the files the median kernel file includes, chk read 2225
  before this, and 706 after.
- **A path with no file is tried once** (step 309). An `#include` tries the directories in turn,
  and a kernel header misses in a few before it is found, each time it is included. Files don't
  come and go while chk runs, so it remembers each path it found no file at, in the table that
  holds the guarded headers: the median kernel file tried 4172 such paths before, and 1228 after.
- **The scanner skips runs at once** (step 310). A name's letters, blanks, a comment's text and
  the text of lines `#if` leaves out are skipped as a run, the column moved once, not a character
  at a time through `next_char`; a newline or a backslash, which may start a splice, ends a run.
- **A wide string is no name** (step 311). `L"x"` and `L'x'` are each one token that starts with a
  letter, so the preprocessor took them for identifiers, and accepted `#define L"x" 1`.
- **Each name has a number** (step 312). The scanner looks a name up once, in the table of
  `names.c`, and the token carries its number, in what was padding. The macros are an array that
  the number indexes, so finding one hashes and compares no text, however often a token is read
  again from an expansion.
- **Symbols are found by number too** (step 313): each name has its own list of the parser's
  symbols, and the semantic phase's table of names with linkage is an array as well.
- **Object-like macros without `##` share their body** (step 315). Each expansion reads the
  tokens of the definition, giving each its location at the use as it goes. The first also takes
  the name's spacing. Pasting and substituting arguments still build a list of their own.
- **Expansions are freed once read** (step 304). When an expansion has a list of its own, it is
  freed when the last token has been read, as are a call's arguments once the expansion
  is made: whatever reads them takes copies. Before this, the median kernel file's peak memory was
  194 MB, and after, 111 MB. The rest of what chk allocates lives until it exits (see `alloc.c`).
- **A token is 40 bytes** (step 305b), not 56: its fields are ordered to leave no gaps, and its
  three flags are a bit each. Every list of tokens and every node of the tree holds them, so
  the median kernel file's peak went from 111 MB to 97 MB.
- **A node is as big as its kind needs** (step 308). The fields only declarations, tags, type
  names, asm statements and labels use are in an anonymous struct at the end of `struct node`,
  and a node of any other kind is allocated without it: 128 bytes, not 256. Most nodes are
  expressions and statements, so the median kernel file's peak went from 97 MB to 76 MB. A
  node of the short kinds must never use those fields: AddressSanitizer, with every node
  allocated on its own and a guard zone wider than the part left out, finds one that does.
- **A third child and a definition share a pointer** (step 321). An `if`, a conditional expression
  and `__builtin_choose_expr` have room for a third child where a type keeps its definition.
  Moving `value_known` next to the node kind also fills a gap. On x86-64 the two node sizes
  are now 112 and 240 bytes.
- **The build uses `-O3`** (step 323). With GCC 16 on x86-64, chk used about 5% less user CPU
  time checking the kernel than with `-O2`. The executable gained about 35 KiB of code.
- **Names are hashed as they are scanned** (step 324), carrying the hash across line splices.
  **The keyword checks are saved by name number** (step 325), including the answer that a name
  is an ordinary identifier. The scanner keeps C's answer separate from the extra GNU keywords
  that the parser recognizes after macro expansion.
- **Predefined macros:** the fixed ones are ordinary table entries, defined by `predefine` as if
  by `#define`; `__LINE__` and `__FILE__` are worked out where they are used. None of them may be
  defined or undefined. `SOURCE_DATE_EPOCH` fixes `__DATE__` and `__TIME__` for the tests.
- **`#pragma once`** (step 326): a file that has it isn't read again. One file may be found under
  two paths, as `x.h` and as `./x.h` with `-I .`, so chk compares files by device and inode, with
  POSIX's `stat`, and remembers the answer for each path. Comparing the text instead, in C11 alone,
  would take two wrappers of one line, each an `#include_next` in its own directory, for one file.
- **Other pragmas are ignored**, but for GCC's `pack`: C99 says one chk doesn't know is ignored.
  `_Pragma` is only checked for its form.
- **Few GCC extensions.** chk parses only those the system headers need: see "System headers
  design".

Not done yet, each a step when we want it:

- `#include MACRO`, where a macro expands to `"file"` or `<file>` (C99 6.10.2)
- a line of `#error` or `#pragma` that isn't valid tokens, such as `#error don't`: GCC takes it
  as text, chk stops at the scanner
- `__STDC_IEC_559__` and the other optional predefined macros

## Error recovery design

chk goes on after an error, to report the others in the file. An error function returns, and its
caller makes do: there is no `setjmp`, which would skip whatever the functions in between had left
to put back. The rule is that an error that only follows from another must not be printed, and
`tests/run.sh` holds every `err` test to it.

- **A limit** (step 328): chk stops after 20 errors, or `-fmax-errors=N`.
- **The scanner** (step 328) makes a token of its kind of the text all the same: `0889` is still a
  number, and a string with no closing quote ends with its line. A comment that never ends takes
  the rest of the file, so chk stops there.
- **The preprocessor** (step 328): a directive with an error does nothing, and the rest of its line is
  skipped. An `#if` whose expression has an error is false, with no other error in it: its
  evaluator is sent to the end of the line, where nothing matches. A macro call with the wrong
  number of arguments is read as the macro's name alone. chk still stops at a file it can't open,
  a call that takes the rest of the file, and an error in a `-D`.
- **The parser** (step 329) makes the current token an end of file after an error. It matches nothing
  that a parse function looks for, and no loop goes on at it, so each returns, closing its scopes on
  the way, back to the loop over declarations, block items or members. That one calls `recover`,
  which skips to where the next item may begin: after a `;`, at a `}`, at the body of an `if` or a
  loop, or at a line that starts a declaration or a statement.
- **The parser is silent** about a token on the line of an error already printed or right after it,
  and about one that can't start an item where `recover` stopped, such as a `}` too many.
- **The semantic phase runs only if there was no error before it**: the tree may lack a declaration,
  and each use of its name would be an error.
- **The semantic phase, in declarations and statements** (step 330): a check reports its error and
  the walk goes on. A declaration whose type has an error gets the error type, `TY_ERROR`, which is
  compatible with any other, so that nothing more is said about it; a typedef's own type becomes it
  in place, for every use of the name. An expression whose type would be the error type, or be built
  on it, has no type, `etype` NULL: an operator with such an operand checks nothing, and has none.
- **The semantic phase, in expressions** (step 331): an expression with an error has no type either.
  An undeclared name is reported once in a function. The value of a constant with an error, such as
  `case 1 / 0:`, isn't known, as that of a `sizeof` may not be. In a brace list, the items after one
  with no known place are passed over, up to the next designation; how many elements the list gives
  its array isn't known then.

## System headers design

chk checks a program that includes the C library's headers, as `cc` finds them, and its own
source files are the proof: `make selfcheck` runs `chk -I <each directory cc -E -v lists>` on
them. A survey of GCC 16 and glibc on x86-64 Linux (Dec 2026) planned the phase; at its end,
every C99 standard header but `<complex.h>` and `<tgmath.h>` is accepted, and so are
`<unistd.h>`, `<pthread.h>`, `<sys/stat.h>` and the others tried.

- **chk defines no `__GNUC__`, and that is what keeps most extensions away.** glibc's headers
  work with compilers other than GCC: without `__GNUC__`, `<sys/cdefs.h>` defines
  `__attribute__`, `__asm__`, `__inline` and their kind away, and they never reach the parser.
  Defining it would claim every GCC extension.
- **The target is the machine chk runs on** (step 133). chk is no compiler and has no target of
  its own, but headers choose their layout by `__x86_64__` and the like. chk predefines those of
  a fixed list that the compiler that built it defines, each in an `#ifdef` of its own in
  `pp.c`. They are not C's, so a program may undefine them. The output differs by machine, so
  `tests/target` compares `chk -E` with `cc -E -P` instead of a `.expected` file. The semantic
  phase makes the target an option: see "Target design".
- **The extensions that remain are parsed, each where GCC allows it:**
  - `#include_next` (step 134) looks in the `-I` directories after the one the current file came
    from, so GCC's `<limits.h>` can include glibc's
  - `__builtin_va_list` (135a) is a typedef name the parser knows before any file, of a type
    kind of its own; `0` may be passed as one, or stored in one, where the target's is a pointer
    (334), as GCC has it: an array on x86-64, which only a parameter makes a pointer, a `char *` on
    i386, and a struct on aarch64
  - `__builtin_va_arg(ap, T)` (135b) and `__builtin_offsetof(T, m)` (136) are keywords and
    primary expressions, since they take a type; the member is a list of designator nodes
  - `__extension__` (137) is a keyword that makes no node, before a declaration, a member or an
    operand
  - anonymous struct and union members (138) are C11, a field node with no name
  - `__restrict` (173) is another spelling of `restrict`: OpenBSD's `<sys/cdefs.h>` defines
    `__attribute__` and `__inline` away for a compiler that isn't GCC, but not `__restrict`, which
    every compiler it knows accepts, and `<stdio.h>` uses it in prototypes, `FILE * __restrict`
- **The corpus has no real system headers**, which differ from one machine to the next: each
  step's tests use small headers of their own. `make selfcheck` is the real thing, outside
  `make test`.

Not done yet, each a step when we want it:

- GCC's imaginary constants, `1.0iF`: `<complex.h>`, and `<tgmath.h>` through it, stop at
  `_Complex_I`
- inside a block, `__extension__` is skipped before chk tells a declaration from a statement,
  so `__extension__ if (c) ;` gets through, which GCC rejects
- the system directories are given with `-I`: plain `chk file.c` doesn't find `<stdio.h>`

## Planned

The semantic phase is done (see "Semantic phase"). Next is the Linux kernel: chk accepts its
source tree, first through the parser, then through the semantic phase (see "Linux kernel
design"). The Safe C checks wait.

### Linux kernel design

The goal is that chk accepts every C file of the Linux kernel that `make defconfig` builds for
x86-64, with the flags each one is compiled with. A survey of Linux 7.4-rc5 (Dec 2026) planned
it: built out of tree with GCC 16, defconfig compiles 3032 C files (and 72 assembly ones),
`-std=gnu11 -fms-extensions -funsigned-char -fshort-wchar`.

- **GNU C is a dialect, and C stays the default.** The kernel is written in GNU C, and every file
  needs nearly all of it through the common headers: in a sample of 310 files preprocessed by
  GCC, over 280 use each of `__attribute__`, `asm` and `asm goto`, `typeof`, `__auto_type`,
  statement expressions, `__builtin_*` functions, `_Generic`, `__int128`, case ranges, `?:` with
  no middle operand, `__seg_gs`, and the spellings `__inline__`, `__volatile__` and `__signed__`.
  `-std=gnu11` (or `gnu99`, `gnu17`) turns GNU C on: it defines `__GNUC__`, so headers take their
  GCC branches; adds the syntax; and relaxes what GCC relaxes, such as `int a[0]`, `sizeof (void)`,
  arithmetic on `void *`, and `char *` against `unsigned char *` (`-Wno-pointer-sign`). Without
  it chk accepts C as before, and the scope decision in AGENTS.md says so. C11's own features
  (`_Static_assert`, `_Alignof`, `_Alignas`, `_Generic`, `_Noreturn`, `_Thread_local`) join the
  one language, as C99's did.
- **Parse first, then check.** Milestone 1 is every defconfig file through the preprocessor and
  the parser; `--parse-only` stops chk there. It was reached with step 248: all 3032 files of
  Linux 7.4-rc5's x86_64 defconfig, each with its own flags. Milestone 2 is the semantic phase,
  which needs more:
  the types of the builtins, struct layout with `packed` and `aligned` (the kernel's
  `_Static_assert` and `BUILD_BUG_ON` compare `sizeof` of structs), and `__builtin_constant_p`
  and its kind in constant expressions.
- **Attributes are parsed, and mostly ignored.** GCC takes `__attribute__((...))` in many places:
  after a declaration's specifiers, a declarator, a member, a struct's keyword or its body, a
  label, a statement (`__attribute__((fallthrough));`). Its arguments are expressions or names.
  The parser reads them where GCC allows them and keeps them on the node; the semantic phase reads
  only those that change what it checks, `packed` and `aligned` first.
- **`asm` is kept as text and operands.** Basic `asm("...")`, extended asm with outputs, inputs,
  clobbers and `goto` labels, an asm label on a declarator (`int f(void) asm("g")`), and asm at
  file scope. The operands are expressions the semantic phase checks; the template is a string.
- **The builtins.** Those that take a type are keywords, as `__builtin_va_arg` and
  `__builtin_offsetof` are: `__builtin_types_compatible_p`, `__builtin_choose_expr` (whose
  constant first operand picks the type). The rest are functions the parser knows before any
  file, as `__builtin_va_start` is; the semantic phase gives each its type from a table.
- **The preprocessor:** the options `-D`, `-U`, `-include` and `-nostdinc`; with GNU
  C, `__has_attribute`, `__has_builtin`, `__has_include`, `__COUNTER__`, `, ## __VA_ARGS__` and
  `__VA_OPT__`; `#include MACRO`, which the trace events use; and the GCC version macros of the
  compiler chk names. `-funsigned-char` and `-fshort-wchar` change the target's `char` and
  `wchar_t`.
- **Measured, not in the corpus.** The kernel isn't test input: each step's tests are small
  files, checked against `gcc -std=gnu11 -pedantic-errors` where GCC has an opinion.
  `python3 tests/linux.py BUILD` (step 192) runs chk on every C file of a kernel built with
  `make O=BUILD`, with its own options from `compile_commands.json` (which the kernel's
  `scripts/clang-tools/gen_compile_commands.py -d BUILD` writes), and counts what it accepts and
  the first error of the rest; `--gcc-cpp` has GCC preprocess instead, so the parser can be
  measured before the preprocessor is ready. A command with `-m32`, as the 32-bit vDSO's are,
  is checked for `i386-linux` (step 286). Python, as the JSON and the shell-quoted commands
  are more than `sh` reads well. The count goes in this section as it grows.

Steps, in order:

1. **Measuring:** `--parse-only` (step 191); `tests/linux.py` (192).
2. **The driver:** the options in one struct (step 193); `-D` and `-U` (194), in order after the
   predefined macros, by the rules of `#define` and `#undef`, so a different redefinition is an
   error where GCC warns; `-include` (195), each file read in order before the file, looked for
   from the working directory, then the `-I` ones; `-nostdinc` (196), which changes nothing, as
   chk looks only in the `-I` directories; `-ffreestanding` (197), `__STDC_HOSTED__` 0; `-std=`
   (198), where `c89` to `c23` change nothing and `gnu89` to `gnu23` turn on GNU C, which so far
   claims GCC 16.2.1, the GCC the survey built the kernel with: `__GNUC__` 16, `__GNUC_MINOR__` 2,
   `__GNUC_PATCHLEVEL__` 1 and `__GNUC_STDC_INLINE__`, as the kernel picks its code by them
   (`__typeof_unqual__` from GCC 14); `__STDC_VERSION__` stays C99's until chk's C11 is done;
   `-funsigned-char`, `-fsigned-char` and `-fshort-wchar` (199), which change a copy of the target,
   so the macros and the semantic phase both see them; `-fms-extensions` (200), which lets a struct
   or union named by its tag or a typedef be an anonymous member, `struct S;` and `T;`, as GCC's
   does, and gives such a member a place for errors. The kernel's C files use no `-isystem` and no
   `-U`.
3. **C11:** `_Static_assert` (as a declaration, a member and a statement), `_Alignof` and
   `_Alignas`, `_Noreturn`, `_Thread_local`, `_Generic`. `_Static_assert` (210) is a
   declaration that declares nothing, at file scope, in a block or a `for` header, or among a
   struct's members; not a statement, as after a label or as an `if`'s body, which C11 doesn't
   allow and GCC rejects. Its message is required, as in C11. The semantic phase evaluates it as
   a case value; one that needs `sizeof`, which waits for the sizes of types, passes for now.
   `_Alignof` (227a) takes a type name alone, in parentheses, and is a unary node like
   `sizeof`'s: a `size_t`, and an integer constant whose value waits for the layout of types,
   even of a variable length array. Not of a function, nor of an incomplete type.
   In GNU C (227b), `__alignof__` and `__alignof` spell it too, and it takes whatever
   `sizeof` takes, an expression as well, of its type, but not a bit-field. A name alone is
   its object's or function's own alignment, as GCC has it, so one of incomplete type has
   one: `__alignof__ s`, with `extern struct S s`, though not `__alignof__ *p`.
   `_Generic` (232) is a `generic` node, with `generic_assoc` nodes for its associations. The
   semantic phase checks every association's expression, selected or not, and that each type
   is a complete object type, not variably modified, none compatible with another's, with one
   default at most. It selects the one whose type is compatible with the controlling
   expression's, converted as a value is, so `const int` selects `int` and an array a pointer,
   or else the default, and links it in `decl`; the node is then what that expression is: its
   type, unconverted, and an lvalue, a constant or a null pointer constant if it is one.
   `__builtin_types_compatible_p(a, b)` (228) is a keyword of GNU C taking two type names: an
   `int` constant, 1 if they are compatible, qualifiers at the top and on an array's elements
   aside, else 0.
4. **GNU spellings and types:** `__inline__`, `__volatile__`, `__const__`, `__signed__`,
   `__restrict__`, `__alignof__`, `__thread`, `__int128`, the address spaces `__seg_gs` and
   `__seg_fs`. GCC's other spellings of the keywords chk has (211), `__inline` and
   `__inline__` and the like, `__restrict__` and `__complex__`, are keywords in GNU C only: the
   parser asks `gnu_keyword` about each name as it takes it. In C they stay names, as only
   `__restrict` and `__extension__` are needed by the system headers. The token keeps its text.
   `__seg_gs` and `__seg_fs` (229), x86's named address spaces, are qualifiers like `const`.
   An automatic object can't be in one, nor can a pointer be assigned to one of another address
   space, generic ones included, either way, as GCC has it. They are keywords on every target
   for now, though GCC knows them on x86 only, where it also defines `__SEG_GS` and `__SEG_FS`.
   `__int128` (231), alone or with `signed` or `unsigned`, is GNU C's integer of 16 bytes,
   whose rank is above `long long`'s. GCC has it on a target whose `long` is 8 bytes, and says
   so with `__SIZEOF_INT128__`; on another, chk reports it, as GCC does. As chk computes
   constants in 64 bits, a value of either type waits, as one of `sizeof` does.
   A struct or union with no members (213), `struct S {}`, is GNU C's, and its size is 0: the
   kernel's come from a configuration that leaves out every member. `has_body` tells it from
   `struct S;`, which has no body; an enum has none that is empty, in GNU C either.
   A `;` that ends no declaration (221), at file scope or among a struct's members, as the
   kernel's `KCFI_REFERENCE(f);` leaves one, is nothing in GNU C, and an error in C.
   An empty brace list (233), `= {}`, fills an object with zeros in GNU C, as in C23: a
   scalar, an aggregate, a compound literal, and a variable length array too, which takes no
   other initializer. An array of unknown size gets no element, as in GCC.
   The typedef names `__int128_t` and `__uint128_t` (245) are predeclared in GNU C where the
   target has `__int128`, as GCC has them.
   The types `_Float32`, `_Float64`, `_Float32x`, `_Float64x` and `_Float128` (248), which
   glibc's headers use once chk claims to be GCC 7 or later, are GNU C's: one token whose
   spelling names the kind, a whole type alone, each a type of its own with its format's size.
   The usual arithmetic conversions order them by their format's precision, then a `_FloatN`
   above a standard type above a `_FloatNx`, as GCC and C23 do. Not yet: `_Complex` with them
   (a complex operand with one gives the standard complex type nearest it), their constants'
   suffixes such as `f128`, and GCC's `__FLT32_MAX__` and the like.
   Binary constants (241), `0b101`, are scanned only in GNU C, after `0b` or `0B` and a digit,
   which must be 0 or 1; in C the `b...` is an invalid suffix. Like hex and octal ones, one too
   large for `int` may be unsigned, and `#if` reads them too.
   The escapes `\e` and `\E` (242), GCC's escape character, 27, are GNU C's too: the scanner
   knows the dialect wherever the preprocessor sets one up.
5. **Attributes**, in every position. `__attribute__` (212a) is a keyword of GNU C; each attribute
   in it becomes an `attribute` node, its name as written and its arguments read as expressions
   (so `format(printf, 1, 2)` and `mode(DI)` hold names nothing declares; what each means is the
   semantic phase's, in milestone 2). A declaration keeps its attributes in `attrs`: those among
   the specifiers, in any position, go to each name declared, and to a type name's node; a
   declarator's own (214), after it and before an initializer, or after a member's width, follow
   them. GCC rejects them between a function definition's declarator and its body, and so does
   chk. Those among a pointer's qualifiers (217), as in `void * __must_check f(void)`, go with
   that pointer's type, in its `attrs`, and the dump prints them after its `*`. Then come those
   of a tag and of a body, of an enumerator, in a type name's declarator, and on a statement or
   a label.
   In a block (234), attributes may start a declaration, which takes them among its
   specifiers, or a null statement, which keeps them: the kernel's `fallthrough;` is
   `__attribute__((fallthrough));`, and stands where only a statement may go too. No other
   statement takes them: GCC takes none in a block, and after a case label only some, as the
   attribute decides.
   Attributes after `struct`, `union` or `enum` (237) are the type's, which its node keeps in
   `attrs`, when it has a body or declares the tag alone; where it is only named, GCC ignores
   them, and so does chk.
   Attributes after a declarator's `(` (239), as in the kernel's `(__efiapi *f)(void)`, go with
   the first pointer inside, before those after its `*`, where a declarator follows; where a
   parameter list does, with its first parameter, which the dump doesn't show yet; and with
   nothing, where the list is empty or a name stands alone.
   Attributes before a later declarator of an object or a typedef (244), as in the kernel's
   `int a, __maybe_unused b`, are its own, before those after it; GCC takes none before a later
   member's.
   Attributes after an enumerator's name (332), before its `=`, are its own, as GLib marks a
   deprecated one; GCC takes none before the name or after the value.
   Attributes after a label's `:` (246), as the kernel's `failed: __maybe_unused` has them, are
   the label's, kept in its node's `attrs`; its statement follows them.
6. **`asm`**, in every form. `asm`, `__asm` and `__asm__` are a keyword in GNU C only, as in
   GCC; in C, `asm` is a name. An asm statement (218a) has a template, a string, and in
   extended asm its outputs, inputs and what else it changes, after a `:` each: an `asm` node,
   with `asm_output`, `asm_input` and `asm_clobber` nodes in `rhs`, in order. It takes
   `volatile` and `inline`, each once, and none at file scope, where it may stand as well. The
   semantic phase checks each operand's expression, and that an output is an lvalue, not
   `const`; what the constraints mean is the target's, left to the compiler. An asm label
   (220a), `register unsigned long sp asm("rsp")`, comes after a declarator and before its
   attributes, on an object, a function's declaration or a typedef, in `asm_label`; GCC takes
   none on a parameter, a member or a function's definition, and nor does chk. With one,
   `register` may stand at file scope, for a global register variable. `asm goto` (230), with
   `goto` a third qualifier, lists the labels it may jump to in a fifth section, after the
   clobbers, which it must have and only it may: `asm goto ("jmp %l0" :::: out)`. Each is an
   `asm_goto` node, which the semantic phase links to its label as it does a `goto`'s; a label
   is listed once.
7. **GNU expressions and statements:** `typeof` and `__auto_type`, statement expressions, `?:`
   with no middle, case ranges, designator ranges `[a ... b]`, labels as values and `goto *p`,
   `__label__`, casts to a union. A case range (222), `case 'a' ... 'z':`, puts a `range` node
   where the value was, low end in `lhs` and high end in `rhs`; the semantic phase converts
   both ends to the switch's type, and no value of one may be another case's. A range whose low
   end is above its high end has no value, which GCC only warns about.
   A statement expression (223), `({ int t = x; t * t; })`, is a `stmt_expr` node around its
   block, wherever a `(` may start an expression: after a cast's, `sizeof`'s or a primary
   expression's. Its value is its last statement's, converted as a value is, if that is an
   expression statement, and otherwise it is `void`; a label on that statement doesn't change
   it (225), as in GCC. Only a function's body may hold one.
   `typeof` (216a) is a whole set of specifiers, as a typedef name is, in its five spellings of
   GNU C (`typeof_unqual` is C23's alone): of a type name, it is that type, which the parser
   knows; `__typeof_unqual__` drops the qualifiers, those of an array's elements too.
   Of an expression (216b), the parser keeps a placeholder type, `TY_TYPEOF`, which the semantic
   phase fills in, in place, before it reads the declaration: an array or a function keeps its
   type, and a bit-field is an error, as with `sizeof`. `extern typeof(f) f;`, as the kernel's
   `EXPORT_SYMBOL` writes, declares a function, so that phase makes the object the parser took
   it for a function. `--parse-only` prints the placeholder as written.
   `__auto_type x = e` (226), which the kernel writes `auto`, uses the same placeholder: its
   expression is the initializer, and its type is e's value's, an array or a function converted
   and the value's own qualifiers gone. It declares one object, a name alone, with an
   initializer that is no brace list, and nothing else; the name is declared after e, as GCC
   has it, so `__auto_type x = x + 1` means an x further out.
   `a ?: b` (235), the middle operand left out, is a `cond` node with no `rhs`: the semantic
   phase takes the condition for it, as its value is, so its type is `a ? a : b`'s, and it is a
   constant as that would be.
   `__label__` (236) declares local labels at the start of a block, `label_decl` nodes first in
   its list, after which something must follow. A label of that name in the block, nested ones
   included, is the declaration's own and not the function's, so another block may have its
   own, as the kernel's `_THIS_IP_` does in each statement expression; a `goto` or an
   `asm goto` label in it goes there. A block declares a name once, and defines its label
   once.
   A designator range (240), `[a ... b]`, keeps its high end in the designator's `rhs`. Both
   ends are index designators, the low end no greater than the high one, and each element
   between them gets the value; the list goes on after the high end, which counts toward the
   size of an array of unknown size.
   Labels as values (247): `&&name`, a `label_addr` node, is a `void *` linked to a label of
   the function as a `goto` is, a local one's too, and an address constant, for the kernel's
   static jump tables; outside a function it is an error. `goto *e`, a `computed_goto` node,
   needs a pointer, which an array isn't before it is converted, as GCC has it.
8. **The builtins**, as keywords and as known functions. Those that are functions (249) are
   declared in GNU C before any file, as GCC has them: `builtins.c` gives each its prototype in
   a short code, which `predeclare` reads; one that takes any type, such as
   `__builtin_constant_p` or `__builtin_add_overflow`, is declared with `()`. Not yet:
   `__builtin_choose_expr`, `__builtin_has_attribute` and `__builtin_counted_by_ref`, whose types
   depend on their operands.
9. **The preprocessor's GNU parts**, and `#include MACRO`. A character that is no other token,
   such as `@` (215), is a preprocessing token of its own (C99 6.4), as in the kernel's macros
   for the assembler, `@progbits`: `-E` prints it, `#if` takes it for no operator, and only the
   parser rejects it, where it was used. `__has_attribute` (205) is a built-in
   of GNU C, which works like a function-like macro, anywhere: its operand is macro-expanded, as
   GCC's is, and must be a name or `scope::name`; the answer is GCC 16's, from a table of the
   attributes it knows on x86, each value checked against it (1, or C23's 202311 for a standard
   attribute, plain; `gnu::` and `__gnu__::` are the scopes it knows). It came first, as the
   kernel's `compiler_types.h` asks it before any declaration. `__has_builtin` (206) works the same
   way, and is 1 for the GCC built-ins chk knows, in `builtins.c`: those the kernel uses or asks
   about, 69 so far with those of other programs. It says what chk knows, not GCC: a header that asks it before using a
   built-in then doesn't use one chk would reject. The table grows as the builtins step does. A
   named `...` (207), `#define f(fmt, args...)`, is the GNU spelling of C99's: the name takes the
   rest of the call, and `__VA_ARGS__` is nothing in such a body, which GCC only warns about.
   GCC's `__SIZEOF_*__` and byte order macros (208) are predefined in C as in GNU C, as the limits
   are: the kernel checks `__CHAR_BIT__ * __SIZEOF_LONG__` against its word size with `#error`.
   `__SIZEOF_INT128__` waits for `__int128`, as it says there is one; OpenBSD's Clang, like
   any Clang, has no `__FLOAT_WORD_ORDER__`. Of the 351 macros GCC 16 predefines and chk didn't,
   the kernel uses about 30; `__ATOMIC_*` will come with the `__atomic` built-ins.
   A GNU C call may leave out what `...` takes, comma and all (209), as C23 lets it, and `, ##
   __VA_ARGS__` then drops the comma; given arguments, even an empty one, keep it, and `##` joins
   nothing. GCC does this in every mode; chk only in GNU C, as in C99 `,` and `2` make no token.
   One case more (224): when `...` is the macro's only parameter, an empty argument drops the
   comma too, as GCC's GNU mode does, so the kernel's `__CLOBBERS_MEM()` is just `"memory"`.
   `#include` of any other line (238) expands it first, as an argument is (C99 6.10.2p4): it
   must then be a string in quotes, alone, or tokens from a `<` to a `>`, which name the file as
   their spellings do, with a space between two that had one, as the kernel's
   `#include TRACE_INCLUDE(TRACE_INCLUDE_FILE)` needs.
   `_Pragma`'s operand (243) is macro-expanded first in GNU C, as GCC does even in C, so the
   kernel's `_Pragma(__diag_str(GCC diagnostic push))` makes its string there.
   `__COUNTER__` (253) is GNU C's predefined macro, worked out where it is used as `__LINE__`
   is: 0 at its first expansion, then one more each time, as GCC has it; the kernel's
   `__UNIQUE_ID` pastes it into names, so the parser never saw two declarations of one.
10. **The semantic phase under GNU C** (milestone 2): the relaxed rules, the builtins' types,
    struct layout and attributes, the GNU expressions' types.
    `check` takes the options (250), so it knows GNU C. A `void *` and a pointer to a function
    convert to each other there, by assignment and in comparisons and `?:`, as GCC has them, so
    the kernel's `initcall_from_entry` returns a `void *` as a function pointer.
    `void` and a function have the size 1 in GNU C (251), as GCC has it: a pointer to either
    steps by bytes, so the kernel's arithmetic on `void *` is fine, and `sizeof` and
    `__alignof__` take them; a struct before its body still has no size.
    An array may have the size 0 in GNU C (252), anywhere an array may stand, as the kernel's
    `int a[0]` does; a negative size is still an error.
    `sizeof` has a value now (254) where the type needs no struct's layout: a basic type's or a
    pointer's size, the target's, or an array's of those, of a constant length; in GNU C,
    `void`'s and a function's, 1. So `_Static_assert (sizeof (int) == 4)` is checked, and the
    kernel's `__is_constexpr`, which compares `sizeof (int)` with `sizeof (void)`, has a value. A
    struct's, a union's or an enum's size still waits, and so does an array's of them; a variable
    length array's is no constant, as C99 6.6 has it.
    `__builtin_choose_expr(c, a, b)` (255) is GNU C's: `a` if the integer constant `c` isn't 0,
    else `b`, unconverted, so it has that one's type and is an lvalue or a constant if that one
    is; both are checked. Where `c` waits for the layout of structs nothing is chosen yet, and the
    type is `a`'s. With 254's `sizeof`, the kernel's `const_true(x)`, a choice on
    `__is_constexpr(x)`, gets its value.
    A function returning `void` may return an expression of type `void` in GNU C (256), as the
    kernel's `return __memcpy_flushcache(dst, src, cnt);` does; any other value is still an error.
    A struct with a flexible array member may be a member of a struct, anywhere, or an element of
    an array, in GNU C (257), as GCC has it and the kernel's `struct pt_regs` needs; the flexible
    member itself must still be last.
    An array is in its elements' address space (258), so a pointer to a per-cpu array, as the
    kernel's `cpumask_var_t` is, converts to `const void __seg_gs *` in `__verify_pcpu_ptr`.
    An address cast to an integer as wide as a pointer stays an address constant in GNU C (259),
    as GCC has it, so the kernel's `__ADDRESSABLE`, a static `(void *)(uintptr_t)&x`, is constant;
    a narrower integer, or one multiplied, is not, and in C none is, as C99 6.6p9 has it.
    An enum may be named before its enumerators in GNU C (260), as GCC has it: an incomplete
    type, as a struct before its body, so the kernel declares functions that return one, and
    an object, a member or `sizeof` of it is still an error. Reading a value through a pointer to
    an incomplete type, as `*p` with `struct T *p`, is accepted, for a struct as for an enum:
    C99 makes it undefined, no constraint, but GCC rejects it, and chk may too, later.
    An enumerator's value may be one no `int` has in GNU C (261), as GCC has it, for the kernel's
    flags such as `1U << 31`: the enum takes the first type that holds all its values, `unsigned
    int`, `unsigned long` or `unsigned long long` if none is negative, else `int`, `long` or
    `long long`, and each of its enumerators has that type; the dump shows it. An enum whose
    values all fit an `int` is as in C. chk computes in 64 bits, so where GCC 16 goes on to
    `__int128`, as for `-1` and `0xffffffffffffffffUL` in one enum, chk reports an error.
    `__builtin_has_attribute(x, attr)` (262) is GNU C's: 1 where chk finds the attribute, written
    plain or between `__`, on a declaration of the name `x`, on the member `x` names, or on the
    struct, union or enum that the type `x`, or its type, is. Else its value waits, as a struct's
    `sizeof` does: the attribute may come through a typedef, which chk doesn't keep, and one asked
    with arguments, as `aligned(16)`, GCC compares in its own way for each attribute. The
    kernel's `__must_be_cstr` asserts with it that an array is no `nonstring` one.
    `__builtin_constant_p(x)` is folded as GCC folds it (263a): 1 if `x` is an arithmetic
    constant or a string, 0 for anything else, an address or a variable among them; so it is an
    integer constant itself. A `?:` on it may have anything in the arm it doesn't take, as GCC's
    manual has it, which the kernel's `ilog2` needs: a call there sizes a struct's array.
    The built-ins on an integer's bits, `__builtin_clz`, `ctz`, `ffs`, `popcount`, `parity` and
    `bswap`, in each width, are folded too when their argument is a constant (263b), as GCC 16
    folds them: the argument has the parameter's width, and `clz` and `ctz` of 0 are the width.
    `__builtin_clrsb`, the copies of an integer's sign bit, is one of them (333).
    The built-ins on floating numbers (333) are those that give an infinity or a NaN, such as
    `__builtin_inff` and `__builtin_nan`, which are constants, a NaN's if its string is a literal;
    and those that test one, such as `__builtin_isnan` and `__builtin_signbit`, which take a
    number of any real floating type, and no integer, as GCC has it. A test of a constant is an
    integer constant, whose value waits for the values of floating constants.
    A typedef name may be declared again as a typedef of the same type (264), as C11 6.7p3 has it,
    in C too, as the other C11 features: the kernel's headers declare `kernel_ulong_t` twice. The
    same type is more than a compatible one: `int []` and `int [3]`, `int ()` and `int (int)`,
    and an enum and its integer type are not. `tests/err/redeclared_typedef.c`, which held C99's
    rule, now holds this one.
    A left shift of a signed value moves its bits in GNU C (265), as GCC's manual defines it:
    `1 << 31` is the least `int`, as the kernel's flags have it, and `-1 << 1` is `-2`. A count
    that is negative or not below the width is still no constant.
    A struct or union may be cast to its own type in GNU C (266), as the kernel's `(sockptr_t) dst`
    is; GCC's cast to a union from one of its members' types is not there yet.
    `__builtin_strlen` of a string literal is folded too (267): its characters before the first
    whose value is 0, which the kernel's `MODULE_INFO` compares with the string's `sizeof`.
    `__alignof__` takes a member of incomplete type, as it takes a name (268): the kernel asks
    the alignment of a flexible array member, `tfm->__crt_ctx`.
    A pointer converts as if by assignment to one whose integer type differs only in signedness
    (269), `unsigned char *` to `char *`, as GCC has it with a warning the kernel turns off. Only
    the type pointed to may differ, and a comparison, a difference or `?:` keeps C's rule, where
    GCC only warns about a comparison. Nor is dropping a `const` allowed, which GCC also only
    warns about in GNU C.
    A compound literal of a type no array, all of whose items are constants, is a constant value
    (270), which GCC lets initialize an object of static storage duration: the kernel's
    ratelimit state holds `(raw_spinlock_t) { ... }`. An array one initializing an array, which
    GCC also allows, is not there yet.
    `__builtin_counted_by_ref` (271), GCC 16's, takes a member that is an array or a pointer:
    its call is a pointer to the member that the member's `counted_by` attribute names, or a
    `void *` if it has none, which the kernel's `__set_flex_counter` tells apart with `_Generic`.
    The value isn't worked out, so the call is no constant, where GCC folds the `void *` to a
    null pointer.
    An operand of a constant that isn't evaluated may be anything (272), the arm `?:` doesn't
    take or the right one of `0 && x`, as GCC folds it away: the kernel's `_IOC_TYPECHECK`
    names a variable in one, in a case value. Not in an array size, which GCC makes variable
    then. When the condition waits for a struct's layout, so does the result unless neither arm
    is a constant: chk can't tell which is taken, so `sizeof (struct S) == 12 && g` is
    accepted, where GCC, knowing the layout, may reject it.
    `__FUNCTION__` and `__PRETTY_FUNCTION__` are declared in every function body as `__func__`
    is (273), which in C they are the same as.
    The macro `__BASE_FILE__` spells the name of the file chk was given (274), in a header too.
    A comparison of two pointers made of integer constants, `(int *) -1 < (int *) 1`, is folded
    (275), as an unsigned comparison of the addresses, which the kernel's `is_signed_type` of a
    pointer type needs in its trace events. Comparing the addresses of objects, `&a[1] > &a[0]`,
    and a difference of pointers, which GCC folds too, even in C, are not there yet.
    One operand of `?:` may be void and the other anything (276), and the whole is void: the
    kernel's `nfs_errorf` has a void call in one arm and an `int` in the other.
    A parameter of a `transparent_union` type takes what one of the union's members would (277),
    as the kernel's `release_pages` takes pages or folios: a member's type, or for a pointer
    member a null pointer constant, a `void *`, or a pointer with fewer qualifiers, but not one
    whose type differs in signedness. The attribute is seen on a typedef, after the keyword, or
    after the `}` (287). GCC only warns where a qualifier would be dropped.
    A function with `gnu_inline` takes GNU C's older meaning of `inline` (278), which the kernel's
    `inline` asks for: its inline definition is an external one, free of 190a's rule, and an
    inline declaration needs no definition, 190b's; with `extern` too it is an inline definition
    alone, which 190a's rule holds, where GCC only warns.
    As in GCC, the attribute counts only on an `inline` declaration, and every `inline`
    declaration of a name at file scope has it, or none does (301).
    `&` takes the name of an object of type void (279), such as the kernel's linker symbol
    `extern const void __start_notes`. In C chk keeps C99's rule that no void expression is an
    lvalue, though GCC takes `&` of a qualified void object even with `-pedantic-errors`.
    A value of one of a union's members' types may be cast to the union (280), as the kernel's
    `(union ibs_fetch_ctl)config` is: the operand's type, converted as a value's is, must be a
    member's, so neither a null pointer constant nor a `void *` stands in for a pointer member.
    Of a constant, the cast is a constant.
    An integer cast of a pointer made of an integer constant is folded (281), so the kernel's
    `case (unsigned long) SEND_SIG_NOINFO:` is a case value; as GCC has it, a cast to a wider
    integer sign-extends the address, and an array size takes no such value.
    `__func__` is a static array, so its address initializes a static pointer (282); the parser
    marks it, as no list holds it for the semantic phase to see. Its size is the function's name's
    with its `'\0'` (283), which the semantic phase gives it at its first use.
    An address may be the condition of `?:`, `!`, `&&` or `||` in a static initializer (284), as
    the kernel's `SIP_HDR` tests a string or `NULL`: a pointer made of an integer is true if the
    integer isn't 0, any other address is true, and only the arm taken must be a constant. In C
    an address is no arithmetic constant, though GCC folds it even there.
    An array is as qualified as its elements (285), as GCC has it and as C23 does: so a
    `char (*)[32]` converts to a `const char (*)[32]`, as the kernel's `phy_interface_names` is
    passed, and the two may be compared and subtracted. In C they still point to types that are
    not compatible.

Each is several steps; the survey's first errors pick the order within them. Some steps fix what the
survey shows chk did wrong all along: pp-numbers (202), which the scanner read as constants, so
`kmod_ ## 9p`, a name that `-D__KBUILD_MODNAME=kmod_9p` makes, stopped at `9p`. The scanner now
reads any pp-number (C99 6.4.8), `TOK_PPNUMBER`, and `number_kind` makes it a constant, or
reports it at its start, where C does: as the parser takes it, and in `#if`. `-E` prints it as it
is, as GCC does. `#ifdef __LINE__` was false (204), though `defined(__LINE__)` was 1: both now ask
`is_defined`, as `__LINE__` and `__FILE__` are macros (C99 6.10.8); the kernel asks `#ifndef
__has_attribute`, a name of the same kind in GNU C.

Survey so far (`--gcc-cpp --parse-only`): 6 of 3032 files get through. The rest stop at
`__attribute__` (1788) or `_Static_assert` (1238).

### Newer standards

C99 is parsed (Phase 19, see "C99 design"). The C11 features the kernel needs are planned in
"Linux kernel design": `_Static_assert`, `_Noreturn`, `_Alignas` and `_Alignof`, `_Generic` and
`_Thread_local`; anonymous structs and unions are done (step 138). `_Atomic` and the `u`, `U` and
`u8` prefixes of character constants and strings are not planned yet.

### Target design

The semantic phase needs the size of every type: `sizeof`, `_Alignof`, the layout of a struct,
and the evaluation of constants. Those differ from one machine to the next, so chk takes the
target as an option instead of taking the machine it runs on.

- **A target is a table entry,** a `struct target` in `target.h` and `target.c`, with:
  - the size and alignment of each basic type, and of a pointer. The alignment is the one a
    member gets in a struct: on i386, a `double` member is aligned to 4
  - whether plain `char` is signed
  - which types `size_t`, `ptrdiff_t` and `wchar_t` are, since `sizeof` gives a `size_t`, a
    pointer difference a `ptrdiff_t`, and `L'x'` a `wchar_t`
  - the macros it predefines: `__x86_64__`, `__LP64__`, `__linux__` and so on
- **The first targets** differ in what matters to the checks:

  | | `x86_64-linux` | `i386-linux` | `aarch64-linux` |
  |---|---|---|---|
  | `long`, pointer | 8 | 4 | 8 |
  | `long long` | 8, aligned to 8 | 8, aligned to 4 | 8, aligned to 8 |
  | `double` | 8, aligned to 8 | 8, aligned to 4 | 8, aligned to 8 |
  | `long double` | 16, aligned to 16 | 12, aligned to 4 | 16, aligned to 16 |
  | plain `char` | signed | signed | unsigned |
  | `size_t` | `unsigned long` | `unsigned int` | `unsigned long` |
  | `wchar_t` | `int` | `long` | `unsigned int` |

  `_Bool` and `char` are 1, `short` 2, `int` and `float` 4 everywhere. Another target is a new
  entry, for example an LLP64 one, where `long` is 4 and a pointer 8.
- **`x86_64-openbsd`** (step 181) lays out its types as `x86_64-linux` does, as OpenBSD's amd64
  has the same ABI, and predefines what Clang, OpenBSD's compiler, does there: `__OpenBSD__`,
  `__unix__`, `__unix` and `__ELF__`, with the x86_64 ones, and none of Linux's. Clang also defines
  `__FLOAT128__`, which chk leaves out: it promises a `__float128` that chk doesn't parse. It
  writes the limits as Clang does too (step 184), so that `tests/target/macros.c` agrees with
  OpenBSD's `cc`: the same values, the integer ones in decimal, `2147483647` for `0x7fffffff`, and
  the floating ones rounded to their type's `DECIMAL_DIG` digits, `3.40282347e+38F`, with no
  `(double)` cast. The entry's `clang_limits` says so; chk rounds GCC's 36 digits as text. And it
  leaves `__WCHAR_MIN__` undefined (step 185), as the Clang OpenBSD ships does, though newer ones
  define it: OpenBSD's `<stdint.h>` gives `WCHAR_MIN` from its own headers.
- **`--target=NAME` picks one.** Without it, chk takes the entry for the machine it was built on,
  chosen by `#ifdef` in `target.c`; on a machine with no entry, chk asks for `--target`. The
  system headers are the build machine's, so `make selfcheck` keeps the default.
- **The predefined target macros come from the entry,** not from `#ifdef`s in `pp.c`.
  `tests/target/macros.c` keeps checking that the default target defines what `cc` defines.
- **So do the limits GCC's own headers are made of** (step 149b): its `<limits.h>` defines
  `INT_MAX` as `__INT_MAX__`, and its `<stddef.h>` makes `size_t` of `__SIZE_TYPE__`, or of
  `long unsigned int` when that is not defined, which is wrong for i386. chk works out
  `__CHAR_BIT__`, `__SCHAR_MAX__`, `__SHRT_MAX__`, `__INT_MAX__`, `__LONG_MAX__`,
  `__LONG_LONG_MAX__`, `__WCHAR_MAX__`, `__WCHAR_MIN__`, `__SIZE_TYPE__`, `__PTRDIFF_TYPE__` and
  `__WCHAR_TYPE__` from the entry's sizes and types, and writes them as GCC does:
  `0x7fffffffL` for a 4-byte `long`.
- **And so do the floating limits** (step 149d), which GCC's `<float.h>` is made of in the same
  way: `DBL_MAX` is `__DBL_MAX__`. An entry gives the floating format of `float`, `double` and
  `long double`, one of a table of four: IEEE's single, double and quad, and the x87's 80 bits,
  which x86_64 and i386 use for `long double`. The format holds the numbers, and the type the
  way GCC writes them: `F` after a `float`'s, `L` after a `long double`'s, and a `double`'s as
  `((double)...L)`. `DECIMAL_DIG` is the `long double` format's, and `FLT_EVAL_METHOD` the
  entry's: 2 on i386, where the x87 computes `float` and `double` as `long double`.
- **A test can give options,** in a comment like `expect:`: `/* options: --target=i386-linux */`.
  The same file can then be tested for each target.
- **The arithmetic is done in 64 bits on any machine.** A target's widest integer, `long long`,
  has 64 bits. chk's constants are held in an `unsigned long long`, which C99 promises has at
  least that many, wrapped to the target's width of the type. Until step 298, while chk was
  written in C89, which promises no type that wide, they were a type of chk's own, `struct u64`,
  of four 16-bit parts.
  `#if` computed in `long` until step 299, which was 32 bits where chk was built for such a
  machine; it computes in `long long` and `unsigned long long` now, C99's `intmax_t` and
  `uintmax_t` on every target chk knows.

What the target changes in the checks, each in the step that needs it:

- the type of an integer constant: `2147483648` is a `long` on `x86_64-linux` and a `long long`
  on `i386-linux`
- the usual arithmetic conversions: `unsigned int + long` is `long` where `long` is wider than
  `int`, and `unsigned long` where they are the same size
- the values of constant expressions, `sizeof` and `_Alignof`, and the size of an array
- the layout of a struct or a union: each member's offset, the padding, and the size and
  alignment of the whole, bit-fields included
- whether a `char` constant like `'\xff'` is negative

### Name design

The first part of "Names and scopes": every name used in an expression is linked to the
declaration it means, and a name with none is an error.

- **The parser links, the semantic phase checks.** The parser already knows every ordinary
  name in scope, to tell a typedef name from the others ("Typedef design"). So its symbol
  records the node that declared the name, and an `ident` node gets a `decl` field, set where
  the parser reads it: the declaration in scope at that point, or NULL. The scope rules stay in
  one place, the parser, where they are already right:
  - a block, a `for` header, a parameter list, and a function body with its parameters
  - an enumerator's scope begins after its value: in `enum { A, B = A }`, the `A` is the first
    enumerator
  - a variable's scope begins after its declarator, so in `int x = x;` the second `x` is the new
    variable itself, not an `x` from outside
- **The dump shows each link**, as `ident x -> var 3:9`: the kind of the declaring node and where
  its name is. Most golden files change, but only their `ident` lines.
- **The semantic phase walks every expression** and reports `'x' undeclared` where `decl` is
  NULL. Expressions are not only in statements: initializers, enumerator values, bit-field
  widths, case values, designator indexes, and array sizes inside types, `int a[n]`,
  `sizeof (int[n])` and a parameter's `int a[n]`. This walk is the one the step that gives
  every expression a type builds on.
- **C99 declares no function by itself.** C89 took `f();` with no `f` in scope as a function
  returning `int`; in C99 it is an undeclared name like any other.
- **Built-in functions are declared before any file**, as `__builtin_va_list` is: GCC's
  `<stdarg.h>` makes `va_start`, `va_end` and `va_copy` into calls of `__builtin_va_start`,
  `__builtin_va_end` and `__builtin_va_copy`, which no header declares. Each is a `func` node.
  Their arguments are not like any declared function's (`va_start` takes a parameter's name),
  so the step that checks calls will treat them apart.
- **`__func__` is declared in every function body** (C99 6.4.2.2), as
  `static const char __func__[]` holding the function's name: a `var` node of its own, placed at
  the body's `{`, which is in no block's list.
- **Corpus tests that use a name they never declare** were valid to the parser. Each is fixed,
  with a declaration, in the step that makes it an error.

The steps: 149a, the links and the dump; 149b, the macros GCC's headers take the limits of the
types from (see "Target design"), without which `LONG_MAX` would be an undeclared name; 149c,
`__func__`, which `assert` uses; 149d, the macros of `<float.h>`, for the same reason as 149b;
149e, the walk and `'x' undeclared`, with the built-ins. Tags, labels and members are names of
their own kinds, each a later step.

**A name declared twice in one scope** (step 150) is linked the same way. Each symbol knows the
depth of its scope, so when a declaration finds the innermost one of its name at the same depth,
its node's `redeclares` points at it. The semantic phase then applies C99 6.7: a name with no
linkage is declared once in a scope. A function has linkage, and so has a variable at file scope
or declared `extern` in a block; a typedef name, a parameter and an enumerator have none. So
`int x; int x;` at file scope is fine, and `{ int x; extern int x; }` is not. The parameters of a
function definition are in its body's own scope (C99 6.2.1), so `int f(int x) { int x; }`
declares `x` twice: the parser opens no new depth for that block.

A struct, union or enum body written in a type name or a parameter,
`sizeof (struct { int a[n]; })` or `void f(struct s { int x : W; } *p)`, was in no node of the
tree at first, so the walk didn't reach the names in it. Step 153b gives it a place: see "Tag
design".

### Tag design

The second part of "Names and scopes": every `struct S`, `union U` and `enum E` is linked to the
tag it means, so that the semantic phase can find a struct's members, tell when it is complete,
and report a tag used wrongly.

- **The parser links tags, as it links names.** Tags are a name space of their own, but their
  scopes are the ordinary ones (C99 6.2.1), which the parser already keeps right: a block, a `for`
  header, a parameter list, a function body with its parameters. So tags go in the parser's name
  table, each symbol marked as a tag or not, and a lookup sees only its own space: `struct T` never
  finds a typedef `T`, and `T` never finds a tag. A struct or union body is not a scope: a tag
  defined inside one is declared in the scope around it. This replaces "the parser doesn't resolve
  tags" in "Struct, union and enum design": that was written before the parser linked names.
- **Each tag has one node per scope it is declared in**, the entity every use links to:
  - a body, `struct S { ... }`, declares S before the body is read (C99 6.7.2.3), so
    `struct S { struct S *next; }` links its member to S itself
  - `struct S;` alone declares S in the current scope even when an outer S is visible: it is how
    C hides an outer tag before defining a new one
  - any other `struct S`, when no S is visible, declares S in the current scope as an incomplete
    type, and makes its node there, placed at the tag and in no list, as `__func__`'s is
  - any other `struct S`, when an S is visible, means that S, however far out
- **A tagged type gets a `decl` field**, the node of its tag, as an `ident` has one; a qualified
  copy shares it, so `const struct S` is the same S. An untagged struct links to its own body.
  When S is declared again in the same scope, by a second `struct S;` or by the body after
  `struct S;`, that node's `decl` points at the first, and the first is the one types link to. So
  every `struct S` in a scope ends at one node, however many times S is declared there.
- **The dump shows the link in the type**, as `struct S@2:8`: the tag's node, where its name
  is (for an untagged struct, its `{`). `var struct S@2:8 *p` reads as C does with the link added.
  A struct node that declares S again shows `-> struct 2:8`, like an `ident`. 20 golden files
  change, 127 lines, all of them types or tag nodes.
- **Whether S is complete depends on where the use is**, not only on the tag: in
  `struct S; struct S *p; struct S { int x; };`, S is incomplete at `p` and complete after the
  body. The semantic phase walks the tree in order, so it can follow that as it goes; the parser
  only links.

The steps:

- **153a:** tags in the parser's table, the `decl` of tagged types and tag nodes, and the dump.
  Not done: a tag declared in a function definition's parameter list,
  `void f(struct S { int x; } *p) { struct S s; }`, is gone at its `)`, so the body's `struct S`
  declares another S. The parameters are declared again for the body; their tags aren't yet.
- **153b:** a body written in a type name or a parameter, `sizeof (struct S { int x; })` or
  `void f(struct S { int a[n]; } *p)`, gets a place in the tree: the node that holds the type
  (`sizeof`, a cast, a compound literal, `offsetof`, `va_arg`, a parameter) keeps it, the dump
  shows it as a child, and the walk reaches the names in it.
- **153c:** a tag used as the wrong kind, `struct S; union S *p;`, and a tag defined twice in
  one scope, `struct S { int x; }; struct S { int y; };` (C99 6.7.2.3, both constraints).
- **153d:** incomplete types where C needs a complete one: an object, `struct S s;` with S not
  yet defined (a tentative definition at file scope is the exception: it may be completed later
  in the file, C99 6.9.2), a member, and `enum E` before its enumerators, which C has no
  incomplete form of. `sizeof` and member access on an incomplete type come with the steps that
  give expressions their types.

Duplicate members, which need a struct's members, come after.

### Type compatibility design

The last part of "Names and scopes": two declarations of one name with linkage in one scope,
`int x; int x;` or a prototype and its definition, mean one object or function, so their types
must be compatible (C99 6.7, 6.2.7). The step that gives expressions their types needs the same
test, for assignments, pointer comparisons and calls.

- **One function, `compatible(a, b)`, in `sema.c`**, by C99 6.2.7 and the rules of each kind of
  type. Typedef names are resolved already, so it compares what they stand for.
  - **Basic types** are compatible when they are the same kind, `char`, `signed char` and
    `unsigned char` being three kinds, and have the same qualifiers (6.7.3): `const int x; int x;`
    is an error.
  - **Pointers**, the same qualifiers on the pointer and compatible types pointed to:
    `int *p; const int *p;` is an error.
  - **Arrays**, compatible elements, and two sizes whose values are known the same (172d):
    `int a[3]; int a[4];` is an error, but `int a[]; int a[3];` isn't, nor a size that is no
    constant, or whose value comes later, `sizeof (int)`.
  - **Structs, unions and enums**, the same tag: the same node, through the links of "Tag design".
    Two `struct S` in different scopes are two types.
  - **An enum and an integer type**: GCC gives an enum `unsigned int`, or `int` when a value is
    negative (`enum E { A }; enum E e; int e;` is an error; with `A = -1`, not), which needs the
    values: until 172c, an enum was compatible with both, so no valid program was rejected.
  - **Functions**, compatible return types, and:
    - two prototypes: as many parameters, the same `...`, and each pair compatible once adjusted
      (6.7.5.3): an array parameter is a pointer, a function one a pointer to the function, and
      the qualifiers of the parameter itself don't count. So `int f(int a[]); int f(int *b);`
      and `int f(const int); int f(int);` agree. `(void)` is no parameters.
    - a prototype and `()`: the prototype may have no `...`, and each parameter must keep its
      type through the default argument promotions (6.5.2.2), which a call with no prototype
      applies: `int f(); int f(char);` and `int f(); int f(float);` are errors.
    - two `()`: compatible. chk parses no old-style definitions, `int f(a) int a; { }`, so a
      `()` never has parameters.
- **A variable and a function** of one name are never compatible: `int x; int x(void);`.
- **The message names both lines**: `'x' is declared again with another type: the first is on
  line 1`. It doesn't spell the types yet: the dump's printing writes to stdout.

The steps: 155a, `compatible` and the check, with `()` against a prototype taken as compatible;
155b, the promotions that make `()` and a prototype agree or not.

Not in these steps:
- a block's `extern long x;` against a file's `int x;`: they are in different scopes, so not
  linked by `redeclares`. GCC rejects it; linking a block `extern` to the declaration it means is
  a later step.
- composite types (6.2.7): after `int a[]; int a[3];`, `a` has 3 elements. `sizeof` (170a)
  knows such an array is complete, as one with an initializer is, but its size waits for the
  step that computes sizes.
- linkage that disagrees, `int x; static int x;` (6.2.2).

### Expression type design

The third topic of the semantic phase: every expression gets a type, by C99 6.3 and 6.5, and an
operator whose operands have types it can't take is an error. The later topics build on it:
lvalues, constant expressions, then the checks of assignments, arguments and `return` values.

- **A field of its own, `etype`**, which the semantic phase sets on every expression node. `type`
  holds a type as written, which isn't always the expression's: `offsetof (struct S, x)` is written
  with `struct S` and has type `size_t`. For a cast, a compound literal and `va_arg`, the two are
  the same.
- **The dump shows it at the end of the line**, after any link: `binary + : long`,
  `ident a -> var 3:5 : int [3]`, spelled as a type name is, the way `sizeof (int [3])` prints.
  Each step adds it to the kinds of node it types, so the golden files change a few kinds at a
  time, and a script checks that only those lines did.
- **No nodes for conversions.** C converts an operand implicitly: an array to a pointer to its
  first element, a function to a pointer to it, a `short` to an `int`. The tree keeps each
  expression's own type, so a name of array type is `int [3]`, and each operator works out the
  converted types of its operands as it needs them (C99 6.3.2.1, 6.3.1.1, 6.3.1.8). The dump
  then shows what was written; a later step can add conversion nodes if one needs them.
- **Qualifiers stay on an lvalue's type and come off a value's.** A name declared `const int`
  is `const int`, which the lvalue checks need, but `c + 1` is `int`.
- **The target counts here first.** Which types the conversions give depends on sizes: on
  `x86_64-linux` `long` is wider than `unsigned int`, so `unsigned int + long` is `long`; on
  `i386-linux` they are the same size, and it is `unsigned long` (C99 6.3.1.8). So do the type of
  an integer constant, `2147483648` being `long` or `long long`, and `size_t`, `ptrdiff_t` and
  `wchar_t`, which the target names. `int` is wider than `short` on every target chk has, so a
  `short` or `unsigned short` always promotes to `int`.
- **Constants need their values**, to pick a type: C99 6.4.4.1 tries `int`, `long`, `long long`
  (and the unsigned ones, for a hexadecimal or octal constant or a `u` suffix) until one holds the
  value. chk is written in C89, which has no 64-bit type, so a constant's value is held in four
  16-bit parts (see "Target design"), in a small helper the constant expressions will use too.
  A constant that no type holds is an error.
- **What each operator gives**, and what it rejects:
  - names: a variable's, a parameter's or a function's declared type; an enumerator is `int`
  - constants: as above; a character constant is `int` (`L'x'` is `wchar_t`); a floating one
    `double`, or `float` with `f`, `long double` with `l`; a string `char [N]`, N its characters
    after escapes and concatenation, with the `'\0'` (`L"..."`: `wchar_t [N]`)
  - unary `+ - ~`: the promoted operand, arithmetic (`~` integer); `!`: `int`, scalar
  - `*`: what a pointer points to, and only a pointer; `&`: a pointer to the operand
  - `* / % + -`, `<< >>`, `& ^ |`: the usual arithmetic conversions, `%` and the bitwise ones on
    integers only, a shift the promoted left operand; `+ -` with a pointer: the pointer, and
    pointer minus pointer `ptrdiff_t`
  - `< <= > >= == !=`, `&& ||`: `int`
  - `?:`: the converted operands' common type; with pointers it needs null pointer constants,
    so it came with constant expressions (172g)
  - assignments: the left operand's type, unqualified; `,`: the right operand's
  - `++ --`: the operand's type, unqualified
  - calls: the return type, of a function or a pointer to one, and only of those
  - `a[i]`: the element, one operand a pointer (or array) and the other an integer
  - `.` and `->`: the member's type, with the struct's qualifiers added; the member is looked up in
    the struct's body through its tag (see "Tag design"), anonymous members included, and a
    name that isn't a member is an error
  - `sizeof`, `_Alignof`, `offsetof`: `size_t`; a cast, a compound literal, `va_arg`: the type
    written; the `__builtin_va_*` calls: `void`
- **What waits**: the type of a bit-field member narrower than `int`, which promotes to `int`
  (C99 6.3.1.1) now that its width is known.

The steps, a group of operators each: 161a, `etype` and the dump, with names; 161b, the 64-bit
helper and integer constants; 161c, character, floating and string constants; then unary
operators, the arithmetic and bitwise ones, comparisons and logical ones, pointer arithmetic,
assignments and `,`, calls, `a[i]`, members, and `sizeof` and its kin. Each adds the errors its
operators can have.

### Lvalue design

The parser's `is_lvalue` looks only at a node's shape, so it takes `RED = 1` and `f = 0`, where RED
is an enumerator and f a function, and rejects `&"abc"`, a string literal being an object. With
types and links, the semantic phase can say what C99 6.3.2.1 says, and the parser's check goes.

**An lvalue** designates an object:
- a name of a variable or a parameter; not an enumerator, which is a value, nor a function
- a string literal, an array of its characters
- `*p`, when what p points to is an object, not a function
- `a[i]`, `p->x` and a compound literal; and `s.x` when s is an lvalue, so `f().x` isn't one
- not a cast, a call, an assignment or any other operator's result

**What needs one** (C99 6.5.3.2, 6.5.16, 6.5.2.4, 6.5.3.1):
- `&` takes an lvalue or a function designator, a function's name or `*fp`, so `&f` and `&*fp`
  stay valid; the lvalue can't be a bit-field, which may start inside a byte, nor a variable
  declared `register`, which may have no address
- `=`, the compound assignments, `++` and `--` take a *modifiable* lvalue: one that isn't an
  array, isn't of incomplete type, isn't `const`, and isn't a struct or union with a `const`
  member, at any depth, anonymous members and members that are structs included, but not
  through a pointer. A bit-field is modifiable, as `t.b = 1` shows; only its address is out.

**Messages** keep the parser's for what is no lvalue, `lvalue required as left operand of
assignment`, as increment, decrement or `unary '&'` operand, so the tests that show them stay;
the new ones name what is wrong, at the operator: a const object, an array, a struct with a
const member and which, an incomplete type, a bit-field, a register variable. GCC agrees on
each case before it is a test.

**Not here:** C99 6.3.2.1 makes converting a `register` array to a pointer undefined, but no
constraint forbids it, so `ra[0]` is accepted, as GCC accepts it without `-pedantic`. C89's rule
that `f().a[0]` is no lvalue went with C99, where it is one.

**Steps:**
- **171a:** what an lvalue is, in `sema.c`, with the parser's check gone: an enumerator or a
  function is no lvalue, a string literal is one, and `&` takes a function designator too.
- **171b:** `&` on a bit-field or a `register` variable.
- **171c:** modifiable lvalues: `const` objects, arrays, structs with a `const` member,
  incomplete types.

### Constant expression design

Many checks wait for values: an array's size, a case's, an enumerator's, a bit-field's width, and
whether `0` is a null pointer. C99 6.6 says which expressions are constant and what they compute;
the semantic phase evaluates them on the tree, after their types, with the target's sizes.

**What is an integer constant expression** (C99 6.6p6): one of integer type built from integer and
character constants, enumerators, `sizeof` of a type that isn't a variable length array, casts to
an integer type, and operators other than assignment, `++`, `--`, a call and the comma; a floating
constant only right under a cast to an integer type, `(int) 3.5`. An operand that is never
evaluated must still be built of constants, but its value doesn't count, and it may hold a comma
(C99 6.6p3): `0 && 1 / 0` is a constant, 0, but `1 || x` is none.

**Values.** A value is held in 64 bits, as in 161b, with the arithmetic it lacks today:
add, subtract, multiply, divide, the remainder, the shifts, the bitwise operators, comparison
signed and unsigned, and cutting to n bits with the sign extended. Each node is evaluated in its
own type, which the type steps gave it, so the conversions come out as C has them, with the
target's sizes: `(unsigned char) 300` is 44, and `-1 < 0u` is 0. A character constant's value
follows the target's `char`: `'\xff'` is -1 where `char` is signed.

**Not a constant, or not one C allows**, each an error where a constant is needed, as GCC has it:
division or remainder by zero; signed overflow, `2147483647 + 1` and `1 << 31`, though unsigned
arithmetic wraps; a shift by a negative count or by the width or more; a comma; a floating
constant not under a cast. A right shift of a negative number is the implementation's, and GCC's
is arithmetic, `-1 >> 1` being -1.

**Known later.** `sizeof` and `offsetof` are constants whose values need the layout of types, a
later topic, and a floating constant under a cast needs its value read; until then each is a
constant of unknown value: accepted where a constant is needed, but not compared, so
`case sizeof (int): case 4:` isn't reported yet.

**Where the values show.** An error that is about a value prints it, `case value 4294967295 is
already used on line 5`; and the dump shows each enumerator's value, which an implicit one has no
other way to show: `enumerator B = 1`.

**Steps:**
- **172a:** the arithmetic and the evaluator, for case values: each must be an integer constant
  expression, and two in one switch can't have the same value once converted to the type of the
  controlling expression, promoted: with an `unsigned` one, `case -1:` and `case 0xffffffff:` are
  the same, but not with a `long` one.
- **172b:** enumerator values: the next after the last, or the one given, which must be constant
  and fit an `int`; enumerators in constant expressions; the dump shows them.
- **172c:** an enum's integer type, `unsigned int` or, with a negative value, `int`, as GCC has
  it: the promotions and the compatibility of 162 and 155 get it right.
- **172d:** array sizes: of integer type; greater than zero when constant; constant at file scope
  and for an object with static storage; and two declarations of one array with different
  constant sizes don't agree, `int a[3]; int a[4];`.
- **172e:** bit-field widths: constant, not negative, not wider than the type, and zero only
  without a name.
- **172f:** null pointer constants, an integer constant expression with value 0, or one cast to
  `void *`: `p == 0` gets its type.
- **172g:** `?:` gets its type, pointers included.

Not here: an object's initializer that must be constant, an address constant, which belongs to the
initializers; and `#if`, which `pp.c` computes on its own, in 64 bits since step 299.

### Assignment conversion design

A value is converted "as if by assignment" in four places: the right operand of `=`, the
initializer of a scalar, struct or union, each argument of a call with a prototype, and the value of
`return`. C99 6.5.16.1 says which pairs of types may meet there, and one function checks them all,
`check_assignable(s, what, to, from)`, where `to` is the type converted to, unqualified, and `from`
the expression. Each case was checked against GCC with `-pedantic-errors`, which rejects the same
pairs.

- **Allowed:**
  - two arithmetic types: `int i = 1.5;` and `e = 5` for an enum, which C converts silently
  - a struct or union and one of a compatible type
  - two pointers to compatible types, where the left one's target has every qualifier of the
    right one's: `cp = p` but not `p = cp`. Only the first level counts, so `const char ** = char
    **` is an error: `const char *` and `char *` are not compatible
  - a pointer to an object and a `void *`, either way, with the same rule for qualifiers
  - a pointer and a null pointer constant, `p = 0`, `fp = (void *) 0`
  - a `_Bool` and a pointer, `b = p`
- **Errors**, named by what the conversion is part of: `the assignment`, `the initialization of
  'x'`, `argument 2 of 'f'`, `the return`:
  - a pointer made from an integer that is no null pointer constant, `int *p = 1;`, or an integer
    from a pointer, `i = p`
  - pointers to different types, `p = lp`, `fp = fq`, and a function pointer with a `void *`
  - a qualifier dropped from what the pointer points to, naming it: `takes(cp)` for a
    `void takes(int *)`
  - anything else, such as a struct with an `int` or a `void` value: types that don't convert

  The messages describe the mismatch rather than print the types, as chk only spells basic types in
  a message today.
- **Calls** (C99 6.5.2.2): with a prototype, as many arguments as parameters, or at least as many
  with `...`; each argument is checked against its parameter's type, adjusted and unqualified. An
  argument past the parameters, or to a function declared with `()`, isn't checked, but it can't be
  `void`.
- **`return`** (C99 6.8.6.4): a value in a function returning `void` is an error, even `return
  vf();`, and so is a `return` with no value in one that doesn't. The value is checked against the
  return type.
- **Conditions** (C99 6.8.4.1, 6.8.5): the controlling expression of `if`, `while`, `do` and `for`
  must be a scalar, as `?:`'s first operand already is.
- **Not here:** brace initializers and initializing an array, from a string or a list, belong to
  "Initializer design"; so does a global's initializer having to be constant.

Steps:

- **174a:** `check_assignable`, used by `=`.
- **174b:** initializers that aren't a brace list, of a scalar, struct or union.
- **174c:** calls: the number of arguments, each checked, and no `void` argument.
- **174d:** the semantic phase's state zeroed whole, a fix found along the way.
- **174e:** `make msan`, a tooling step: the corpus under Clang's MemorySanitizer.
- **174f:** `return`.
- **174g:** conditions of scalar type.

### Initializer checking design

The parser reads an initializer as written ("Initializer design"): a brace list is an `init` node,
with no idea of the type it fills. Since 174b, an initializer that isn't a brace list, of a scalar,
struct or union, is checked as if by assignment. This topic matches each brace list to its type, and
checks that an object of static storage duration gets constants (C99 6.7.8, 6.6). Each rule below
was checked against GCC with `-pedantic-errors`.

- **The current object** (C99 6.7.8p17-20). A brace list fills an aggregate, an array, struct or
  union, item by item: an array's elements in order, a struct's named members in order (an unnamed
  bit-field takes nothing), a union's first member only. An item that is a brace list fills the next
  element or member whole. One that isn't fills the next scalar, going into nested aggregates
  without braces of their own: `int m[2][2] = { 1, 2, 3, 4 }` and `struct Q q = { 1, 2, 3, 4 }`,
  with a `struct P` and an `int [2]` in `struct Q`. An expression of struct or union type fills a
  member of that type whole, rather than its first scalar, when it can.
- **Each scalar** is checked as if by assignment, with the message of 174b naming the object:
  `the initialization of 'q'`. An `init` node gets as its type the object it fills, so the dump
  shows which aggregate each brace list is for.
- **Errors**: more items than the aggregate has room for (`too many initializers for 'a'`), also
  after a designator; a scalar's braces holding more than one item, or braces of their own (`int s =
  { { 1 } }`, which GCC rejects); an empty list stays a parser error, as C99 has it.
- **Strings.** An array of character type takes a string literal, braces around it allowed: `char
  c[] = { "abc" }`. Its elements must have the string's element type, `char` for `"..."` (any of the
  three character types) and `wchar_t` for `L"..."`. The string may fill the array exactly, its
  `'\0'` left out, `char c[3] = "abc"`, but not more: `char c[2] = "abc"` is an error. An array of
  `int` given `"ab"` is an error too.
- **Designators** (C99 6.7.8p6-7). `.x` must name a member of the struct or union being filled,
  anonymous members included, and `[i]` needs an array, with an integer constant expression for an
  index, not negative and, for an array of known size, less than it. A designator makes its element
  or member the current one, and a plain item after it continues from there: `{ .y = 1, 2 }` has too
  many items for `struct P`. A later item may fill again what an earlier one did, which is valid C.
- **The size of an array of unknown size** is one more than the highest index filled (C99 6.7.8p22):
  `int a[] = { [9] = 1, 2 }` has 11 elements, a string gives its length with the `'\0'`. The
  object's type then has a size, a made-up number node as a string's type has (161c), so `sizeof a`,
  a redeclaration and `(int []) { 1, 2 }` see a complete array.
- **Constant initializers** (C99 6.7.8p4, 6.6p7-9). An object of static storage duration, at file
  scope or `static`, and a compound literal at file scope, takes only constant expressions, as every
  item of its brace list: an arithmetic constant expression, which may hold floating constants and
  casts between arithmetic types; a null pointer constant; or an address constant, the address of an
  object of static storage duration or of a function (`&g`, `a`, `f`, `"x"`, `&s.m`, `&a[2]`), give
  or take an integer constant, or an integer constant cast to a pointer, `(int *) 4`. Not constant:
  a variable's value, `(int) &g`, a struct variable, `1 / 0`. An object of automatic storage
  duration may take anything, its brace list too, as C99 allows.
- **A variable length array** can't be initialized (C99 6.7.8p3), and a compound literal can't
  have one as its type (C99 6.5.2.5p1).

Steps:

- **175a:** brace lists matched to their types: the current object, brace elision, each scalar
  checked, too many items, braces around a scalar; `init` nodes typed.
- **175b:** strings initializing arrays of character type, and an array given neither a brace list
  nor a string.
- **175c:** designators.
- **175d:** the size of an array of unknown size, from its initializer, and of `(int []) { ... }`.
- **175e:** constant initializers for objects of static storage duration.
- **175f:** variable length arrays, which take no initializer, and compound literals of one.

### Layout design

The last part of milestone 2: the size and alignment of every complete type, so `sizeof`,
`_Alignof`, `__alignof__` and `offsetof` have values, as GCC gives them on each target: the
System V ABIs of x86_64 and i386, and AAPCS64 for aarch64. With them, every `_Static_assert` and
`BUILD_BUG_ON` of the kernel is checked, and a case value or an array size made of `sizeof` is
compared, so a layout that is wrong shows as a kernel file rejected. Each step is checked
against GCC on the three targets (`gcc`, `gcc -m32`, and an aarch64 GCC), with `_Static_assert`s
in `ok` tests that GCC accepts too.

- **Basic types** come from the target, as now: `{ size, align }`. `_Alignof` is the ABI's
  alignment, which a member gets in a struct. GNU C's `__alignof__` is GCC's preferred one,
  which differs on i386 alone: 8 for `long long`, `double` and `_Complex double`, though they
  are 4-aligned in a struct. The target gives it as a third number, where it differs. A complex
  type is twice its real type, aligned as it is; an array is its elements', as many times as
  it has; an enum is its integer type's.
- **Structs** lay out their members in order: each at the next multiple of its alignment, the
  whole aligned as its most aligned member, and its size rounded up to that. A union's members
  all start at 0, and its size is its biggest member's, rounded up. A flexible array member
  adds no size but its alignment. In GNU C an empty struct, and a zero-length array, have size 0.
  The layout is computed once per tag, when its body ends, and kept on its node: the size, the
  alignment, and each member's offset, in bits for a bit-field.
- **Bit-fields** go at the next free bit, unless that would cross a boundary of their type's
  alignment, when they start at the next one; a zero-width one moves the next to such a
  boundary. A named bit-field's type aligns the struct as a member of that type would; an
  unnamed one's doesn't, on x86. aarch64's differences are checked against its GCC in that step.
- **Attributes:** `packed` on a struct gives each member alignment 1, and bit-fields go at the
  next bit with no boundary; on a member, that member alone. `aligned(n)` on a struct, a member
  or a typedef raises the alignment to n, and `aligned` alone to the target's biggest, 16; on a
  typedef it may lower it too, as GCC has it. An attribute after a struct's `}` is the type's,
  as GCC has it, so the parser gives it to the tag's node, not to the declarators after it.
- **`#pragma pack(n)`**, `pack(push, n)` and `pack(pop)`, which the kernel's ACPI and Hyper-V
  headers use: a member's alignment is at most n. The preprocessor keeps the value in effect,
  and the parser gives it to each struct body it reads.
- **Attributes on a typedef** are kept with the type it names, as the kernel's
  `typedef u64 __aligned_u64 __attribute__((aligned(8)))` must be 8-aligned on i386 too: a use
  of the name gives a copy of the type that links to the typedef, since a basic type is shared.

Done so far: attributes after a body's `}` are given to the tag's node (287), before any
declarator that follows; those after a declarator stay the declarator's. `_Alignof` and
`__alignof__` have values (288) for basic types, pointers, arrays and enums, and `sizeof` for an
enum, as its integer type; the target gives a preferred alignment where it differs, and a
function's, which GCC's `__alignof__` gives as its code's: 4 on aarch64, 1 on x86. Of an
expression, `__alignof__` is its type's preferred one, but a member's is the one it has in its
struct. A `_Static_assert` whose value is not known yet still passes, so a test that a value is
known needs one that fails. `#pragma pack` (289) is read by the preprocessor, which keeps the
value in effect, with a stack for `push` and `pop`; the parser gives each struct or union body
the one in effect at its `{`, which the tree shows as `pack(1)`. A value that is not 1, 2, 4, 8
or 16, and a form GCC doesn't know, are ignored, as GCC warns. A typedef with attributes gives a
use of its name a copy of its type that links to it (290), `named`; its `aligned` sets the type's
alignment, `_Alignof`'s and `__alignof__`'s both, through typedefs of it too, raising or
lowering it but not its size, as GCC has it. `aligned` alone is 16, the biggest alignment of
every target chk knows; of several, the last counts. Its argument is an integer constant, a
power of 2, whose value may not be known yet (292), as the kernel's `aligned(sizeof (struct S))`
before `S` is laid out: the typedef's alignment isn't known then either. An array whose elements
are aligned to more than their size is an error, as in GCC.
A packed enum (291), as the kernel's `__packed` enums are, has the first integer type that holds
its values starting with `char`, not `int`: unsigned if none is negative. Its values promote to
`int`, and its enumerators are still ints. Structs and unions with no bit-field are laid out
(293) when their body ends, under the `#pragma pack` in effect: the size and alignment are kept
on the tag, and each field's offset, in bits, and its alignment in the struct on the field,
which `__alignof__` of a member gives, 1 under `pack(1)`. `offsetof` adds up its path: each
member's offset, found through anonymous members, and each index times its element's size. A
layout chk doesn't compute yet stays unknown rather than wrong: one with a bit-field, or
`packed` or `aligned` on the struct or a member, and in any type, one that `mode`,
`vector_size`, `ms_struct` or `gcc_struct` changes. The tests of each target's layout are made
from GCC's own answers. Bit-fields are laid out too (294), as a fuzzer that compared 2300 random
structs with GCC on the three targets, some under `#pragma pack`, found GCC does: a bit-field
goes at the next free bit, unless it would span more units of its type's alignment than its type
has, when it starts at the next unit; under `#pragma pack` it never moves. A zero-width one
moves the next member to its type's full alignment, even under pack. A named bit-field aligns
the struct as its type would; an unnamed one does on aarch64 alone, which the target says. A
union's bit-field is as big as its bytes. A width whose value isn't known yet leaves the layout
unknown. The tests of each target were made by the fuzzer. `packed` (295), on a struct's body or
on a member, makes a member 1-aligned, even one of an aligned typedef, and a bit-field never
moves to a unit of its type; but under `#pragma pack` a bit-field aligns the struct as its type
would, capped by the pack, packed or not, as GCC's `update_alignment_for_field` has it. GCC
ignores `packed` on a tag declared without a body and on a typedef, and so does chk. The fuzzer
checked 3500 structs with them, some under `#pragma pack`, each size known. `aligned` (296) on a
member raises its alignment, never lowers it, even a packed one's; of several, the largest. On a
struct's body it raises the struct's alignment, and so its size; of several, the last, as on a
typedef, a type too. `#pragma pack` caps them all. GCC ignores it on a tag declared without a
body, and so does chk. Its value is evaluated as a typedef's is, and one not known yet leaves
the layout unknown; so does an `aligned` bit-field, which the fuzzer didn't try. In C, where chk
reads attributes only as far as the system headers need, no `aligned` reaches a struct. The
fuzzer checked 1800 structs with it, mixed with `packed` and `#pragma pack`, 5900 in all, each
size known.

Steps, in order: attributes after a `}` (287); the alignments of basic types, arrays and enums,
`_Alignof` and `__alignof__` given values (288); `#pragma pack` (289), first, as a struct
defined under it must not be laid out as if it weren't; attributes on a typedef (290); a packed
enum's size (291), which a struct holding one needs; an `aligned` whose value isn't known yet
(292); structs and unions with no bit-field, and `#pragma pack` (293); bit-fields (294);
`packed` (295); `aligned` (296). Until each is done, a
struct it would change gets no layout, so its size stays unknown rather than wrong.

### Semantic phase

The steps, in order: the target; a pass over the tree in `sema.c`, after parsing, whose findings
`--dump-ast` shows; names and scopes; tags; the type of every expression; constant expressions;
`sizeof`, `_Alignof` and the layout of structs; then the checks below, a topic at a time.

Done so far: the target (step 146), and `sema.c` with its first checks, `break` and `continue`
outside a loop (step 147), `case` and `default` outside a switch (148a), and two `default`s in
one switch (148b). The pass walks the statements of each function body, counting the loops and
switches around the statement it is at: a switch counts for `break`, not `continue`, and only a
switch counts for `case`. Each switch keeps its own `default`, which a switch inside it saves
and gives back. Each name in an expression is linked to its declaration (149a, see "Name
design"), the target predefines the limits of its types (149b), and every function body
declares `__func__` (149c); the target also predefines the limits of its floating types (149d).
A name that nothing declares is an error (149e), and so is a name declared twice in one scope
where it has no linkage (150). Lists that grow and are freed share `grow` from `alloc.c` (151).
A label defined twice in one function is an error (152a): labels have function scope, so the
pass keeps each function's labels in one list, whatever blocks they are in. Each `goto` is
linked to its label, and the dump shows the link (`goto out -> label 12:1`), or a `goto` to a
label its function doesn't define is an error (152b). A `goto` may jump forward, so the gotos are
linked once the whole function has been read. Each `struct S` is linked to the node of its tag,
which the dump shows in the type, `struct S@4:8` (153a, see "Tag design"). A body written in a
type name or a parameter is the `def` of the node whose type it is, which the walk reaches (153b).
A tag used as another kind, `struct T; union T *u;`, is an error, and so is a tag with two bodies in
one scope (153c): every node that declares a tag again in a scope is linked to the first, so the
pass keeps the bodies it has seen, and a body whose tag already has one is the second. An object
or a member of a struct, union or enum type that is incomplete where it is declared is an error,
as is `enum E` before E's enumerators (153d). A tag is complete from the `}` of its body on, which
the pass, walking in order, records as it passes; an object at file scope with no initializer is a
tentative definition, so its type is looked at again when the file ends (C99 6.9.2). A member
declared twice in one struct or union is an error (154), where an anonymous struct or union's
members count as the outer one's, however deep. Two declarations of one name with linkage in one
scope must have compatible types (155a, see "Type compatibility design"); a function declared with
`()` agrees with a prototype only if a call with no prototype, which promotes its arguments, would
pass each parameter its own type, and there is no `...` (155b). The build moved to `-O2` (156), which
showed that a declaration with no storage class kept stack garbage as its storage class's kind:
the token is now emptied whole (157). Two declarations of one name must have the same linkage:
`static`, then `extern` or a function with no storage class, is internal twice, but `static`
after a declaration with external linkage, or an object with none after `static`, is an error
(158, C99 6.2.2). A block's `extern`, or a function declared in a block, means the declaration
with linkage further out, if one is visible, and its type must agree (159a): the parser links it
as `outer`, as it links a declaration in the same scope as `redeclares`. Declarations with linkage
that can't see each other mean one object or function too, as two blocks' `extern int y;`: the
pass keeps a table of every name with linkage in the file, and each declaration must agree with
the first of its name, in linkage and type (159b, C99 6.2.2, 6.2.7), as GCC checks. Every array
type's element must be complete where the array is written, in a parameter, a pointer, a typedef or
a type name too (160a, C99 6.7.5.2): the error is at the element's tag, as a type has no place of
its own; an object's or a member's names the object. A function definition's return type and
parameters must be complete at its body, where a prototype needs neither (160b, C99 6.9.1). Every
expression gets a type in `etype`, which the dump shows after a `:` (see "Expression type design"):
so far, names (161a), a parameter's adjusted, `int a[]` being `int *`; and integer constants (161b),
by C99's list of types for each suffix and base and the target's sizes, `2147483648` being `long`
on `x86_64-linux` and `long long` on `i386-linux`. `check()` takes the target for it. Then the
other constants (161c): a character constant `int`, `L'x'` the target's `wchar_t`, a floating
one by its suffix, and a string an array of its characters and a `'\0'`, its size a number node
of its own; an escape counts as one character, and in a wide string so does one written in UTF-8.
The unary operators (162): `+ - ~` give their operand promoted, `!` an `int`, `*` what a pointer
points to and `&` a pointer to its operand's own type; an operand of the wrong type is an error.
The operators take an operand's value, which `converted()` gives: an array or a function becomes
a pointer, and an lvalue loses its qualifiers. The arithmetic and bitwise operators (163):
`* / % + -` and `& ^ |` give their operands' common type, by the usual arithmetic conversions,
which the target decides (`unsigned int + long` is `long` on `x86_64-linux`, `unsigned long` on
`i386-linux`); a shift gives its left operand promoted. Comparisons and the logical operators (164)
give `int`: `<` and its kin compare real numbers or pointers to compatible object types, `==` and
`!=` numbers, complex ones too, or pointers to compatible types, or an object pointer and a
`void *`, and `&&` and `||` take scalars. `==` or `!=` of a pointer and an integer waits for null
pointer constants, and stays untyped until then. Pointer arithmetic (165): a pointer and an integer,
in either order for `+`, give the pointer's type, and `-` of two pointers to compatible types the
target's `ptrdiff_t`; the pointer must point to an object of known size, so not to `void`, a
function, or a type not yet complete, which GCC allows for `void` and functions only as an
extension. Assignments (166a) have their left operand's type without its qualifiers, and a compound
one such as `%=` takes the operands its operator takes, but no pointer on the right of `+=` or `-=`;
`++` and `--` keep their operand's type, which must be real or a pointer to an object of known size;
a comma has its right operand's value. Whether the right operand of `=` may be stored in the left
one waits for the assignment checks. A call (167) has the type its function returns, without
qualifiers: it calls a function or a pointer to one, and what it returns must be complete there; its
arguments wait for the assignment checks. A call node keeps its `(`, and an index its `[`, for
errors. An index `a[i]` (168) is `*(a + i)`: the element, an lvalue with its qualifiers; one operand
a pointer or an array and the other an integer, in either order, the pointer to an object of known
size. Member access `s.x` and `p->x` (169) has the member's type with the struct's qualifiers added,
and links to the field it names, which the dump shows as `-> field L:C`; the members of an anonymous
struct or union count as the outer one's, and the struct must be complete there. `sizeof` (170a) is
a `size_t`, which the target names; its operand, which is not converted, must not be a function, an
incomplete type or a bit-field, and an array of unknown size counts as complete once an initializer
or an earlier declaration with a size has completed it. A cast (170b) has the type it names,
without qualifiers: to void from anything, or else from a scalar to a scalar, but not between a
pointer and a floating number; it keeps its `(` for errors. A compound literal (170c) is an lvalue
of the type it names, qualifiers and all, which must be a complete object type or an array of
unknown size; `va_arg` gives the type asked for, without qualifiers, from a `va_list`, and must not
read a function or an incomplete type; `offsetof` is a `size_t`. Like a cast, each keeps the token
it starts with for errors. `offsetof`'s member (170d) is a path of names and indexes into the struct
or union, which must be complete; each name links to its field, found as member access finds it,
each index is an integer into an array, and the path doesn't end at a bit-field. What is an lvalue
(171a) is the semantic phase's now, not the parser's: it knows what a name is, so an enumerator or a
function is no lvalue, a string literal is one, and `&` takes a function designator too. `&` (171b)
can't take a bit-field, nor a `register` variable or a member of one, `&rs.m`; a member reached
through a pointer, even a `register` one, is in another object. What `=`, `++` and `--` store
into (171c) must be a modifiable lvalue: not an array, not of incomplete type, not const, and not a
struct or union with a const member at any depth, held in a member or an array element but not
pointed to. Constant expressions (172a) are evaluated where a constant is needed, in 64 bits,
each node in its own type with the target's sizes; an operand that is not evaluated, the right one
of `0 && x`, must still be built of constants but may divide by zero. A case value must be one, and
two in one switch can't have the same value once converted to the controlling expression's
promoted type; an error about a value prints it. `sizeof`, `offsetof` and a floating constant under
a cast are constants whose values come later, and aren't compared yet. An enumerator's value (172b)
is the one given, a constant an int has, or one more than the one before; it is kept on its node,
which the dump shows as `enumerator B = 1`, and is the enumerator's value in a constant expression.
An enum's integer type (172c) is `unsigned int`, or `int` once one of its values is negative, as GCC
has it: in the promotions, in compatibility, and for a value of the enum's type, `(enum E) -1`.
An array's size (172d) is an integer, greater than zero if it is a constant, whose value is then
kept for compatibility. One that is no constant makes the type variably modified, which only a
block's identifier with no linkage may be, and not a member; a block's `static` object may point to
a variable length array but not be one. Where a constant may be but needn't be, as in an array size,
a value C doesn't allow in a constant, such as `1 / 0` or an overflow, makes the expression no
constant, as GCC has it (172f): `int a[1 / 0];` is a variable length array. A bit-field (172e) has
any integer type, as GCC allows, and a width that is an integer constant expression, not negative,
no more than its type's bits (one for `_Bool`), and zero only with no name; its value is kept, but
only an enumerator's shows in the dump. A null pointer constant (172f) is an integer constant
expression of value 0, or one cast to `void *` itself: `==` and `!=` take it with any pointer, even
one to a function, and no other integer. One whose value comes later, `sizeof (int) - 4`, is taken
as 0, so no valid program is rejected. `?:` (172g) has the converted operands' common type:
numbers', a struct's, `void`; with a pointer, a null pointer constant takes the pointer's type, two
compatible pointers make one to their composite type, `int (*)[3]` from `int (*)[]` and it, and a
`void *` with an object pointer makes a `void *`, each pointing to a type with both sides'
qualifiers. In a constant expression, its value is the operand it takes, converted to its type. The
right operand of `=` (174a) is converted as if by assignment, as C99 6.5.16.1 allows: two numbers,
two compatible structs, a null pointer constant to a pointer, two pointers to compatible types or
one with a `void *` where what the left one points to has every qualifier of what the right one
does, and a pointer to a `_Bool`. An error names the conversion's part, `the assignment`, and the
mismatch, as chk only spells basic types in a message. So is a scalar's, struct's or union's
initializer that isn't a brace list (174b): `the initialization of 'p'`; the variable's own
qualifiers don't count. So is each argument of a call with a prototype (174c), to its parameter's
type, adjusted and unqualified: `argument 2 of 'f'`, or `of the function called` through a pointer.
A prototype takes as many arguments as it has parameters, `(void)` none, or at least as many with
`...`; an argument past them, or to a function declared with `()`, isn't checked, but can't be
`void`. A `__builtin_va_list` converts to another, as `vfprintf` needs. `check()` zeroes its whole
state at the start (174d): fields that steps 172a to 172f added, such as `unevaluated`, were never
set, so a value error could go unreported by chance, as MemorySanitizer showed. `make msan` (174e)
runs the corpus and chk's own source files through chk built with Clang's MemorySanitizer, so a read
of memory never set fails at the step that makes it. A `return` (174f) has no value in a function
returning `void`, not even a `void` one, and has one in any other, converted as if by assignment to
the return type: `the return`. The condition of `if`, `while`, `do` and `for` (174g) is a scalar,
converted first, so an array counts; a `for` with no condition needs none. A brace list (175a) fills
its object item by item, an aggregate's braces left out or not, as "Initializer checking design" has
it: each scalar is checked as if by assignment, an item past the object is an error (`has more items
than the object takes`), and so are braces inside a scalar's. An `init` node's type is the object it
fills. A string (175b) initializes an array of any character type if it is `"..."`, of `wchar_t`'s
type if `L"..."`, braces around it or not, and may fill it exactly, its `'\0'` left out; an array
given neither a brace list nor a string is an error. chk makes no node for parentheses, so `char c[]
= ("abc")`, which GCC rejects only under `-pedantic`, is accepted. A designation (175c) starts again
from its list's object and goes, designator by designator, to the place it names, into an anonymous
struct or union too; plain items after it go on from there, at the deepest level first, `{ .p.x = 1,
2 }` filling `p.y`. A list is followed with a stack of places, one for each aggregate it is in. An
index whose value waits for the layout of types, `[sizeof (int)]`, stops the checking of its list.
An array of unknown size (175d) takes its size from its initializer, one more than the highest index
its list fills, or its string's length with the `'\0'`: the variable's type, a compound literal's
and the `init` node's become arrays of that size, a made-up number node as a string's has, so the
dump prints the size counted. A size from an earlier declaration comes first: `int a[2]; int a[] = {
1, 2, 3 };` has too many items. An object of static storage duration (175e), declared at file scope,
`static` or `extern`, and a compound literal at file scope take constants, as C99 6.6p7-9 lists
them: arithmetic constants, which may hold floating constants and casts between arithmetic types,
and address constants, of an object of static storage duration or a function, give or take an
integer constant, or an integer cast to a pointer. A value C doesn't allow, as `1 / 0` or an
overflow, makes an integer expression no constant, as GCC has it, and an operand that isn't
evaluated may be anything, `1 ? 2 : g` (C99 6.6p3). GCC accepts more, as C99 6.6p10 lets it, and chk
doesn't: `(long) &g`, `!&g`, `&g == &g`, `"abc"[1]`, `&a[2] - &a[0]`. A var node's `static_storage`
says how long it lives. A variable length array takes no initializer (175f), nor can a compound
literal have one as its type, though a pointer to one may. No object has type `void` (176): not a
local, a `static` one, one with an initializer or a member; `extern void x;` declares one, and `void
x;` at file scope, a tentative definition of external linkage, is accepted as GCC does. No
expression of type `void` is an lvalue, but `*p`, as `&*p` is `p`. No type is a function returning
an array or a function, or an array of functions or of `void`, in a declaration, a member, a
parameter or a type name; an unnamed parameter's node has the position where it starts. A parameter
of type `void` (177), a typedef for it too, is its list's only one, with no name and no qualifier,
`(void)`, in a declaration or any function type; and each parameter of a function definition has a
name (C99 6.9.1p5), but `(void)`'s. `static` or a qualifier in brackets (178) goes only on a
parameter's outermost array, which becomes a pointer; `[*]` only on a parameter, at any level, and
not on one of a function definition (C99 6.7.5.2p1, p4). GCC only warns about `[*]` in a type name
in a block, but C99 makes it an error. No member has function type (179). A flexible array member,
`int a[];`, goes last in a struct, after a named member, where an anonymous struct or union counts
as one and an unnamed bit-field doesn't, and in no union; a struct that ends in one, or a union
holding such a struct, is no struct's member and no array's element, but may be a union's member or
an object (C99 6.7.2.1p2, p16). These are checked once the struct's members' own definitions are, so
a struct defined inside it is known. No array's elements are arrays of unknown size (180), `int
a[][]`, as they would be incomplete (C99 6.7.5.2p1): every size but the outermost is given, or
`[*]`; a pointer to an array of unknown size is a type like any. A struct or union with no tag and
no declarator, `struct { int x; };`, declares nothing (182, C99 6.7p2), and the parser reports it
where it reports `int;`, in a declaration; in a struct it is an anonymous member. `enum E;` was done
in 153d. `typedef struct S;` declares the tag, and is valid C99, which GCC takes with a warning
(189): the parser looks for a lone tag before a typedef's declarators, so it reads as `struct S;`
does, and `typedef struct { int x; };` declares nothing, as without typedef. A storage class goes
where C allows it (183, C99 6.9p2, 6.7.5.3p2, 6.7.8p5, 6.7.1p5): no `auto` or `register` at file
scope, a function definition included; only `register` on a parameter, of any function type; no
initializer on a block's `extern`, though one at file scope may have it; and only `extern`, or none,
on a function declared in a block. `restrict` qualifies only a pointer to an object (186, C99
6.7.3p2), at any level of a type: not an `int`, not what a pointer points to unless that is a
pointer, and not a pointer to a function; in brackets, `int a[restrict 3]`, it goes on the pointer
the parameter becomes. `inline` goes only on a function, not on an object, a parameter or a typedef,
on which the parser now keeps it for this; and not on `main` (C99 6.7.4p1, p4). A `for` header
declares only objects (187, C99 6.8.5p3), with no storage class but `auto` or `register`: no
typedef, function, enumerator or tag, and a tag only mentioned counts, `struct S *p` where no `S` is
in scope. That one has a node in no list, so the parser, which knows what it declared in the
header's scope, gives the decl node the first such thing as `def`, and the semantic phase reports
it. A bit-field promotes by its width (188, C99 6.3.1.1p2): narrower than `int`, to `int`; as wide,
to `int` or `unsigned int` by its type's sign; wider, of a type GCC allows, it keeps its type, as
Clang has it, where GCC gives it a type of its own, `unsigned long:40`. So `s.u3 < -1`, with
`unsigned u3 : 3`, compares signed. The promotions see it so in the usual arithmetic conversions,
unary `+`, `-` and `~`, a shift's left operand, `?:` and a switch; the field keeps its declared
type, and a comma and an assignment don't promote. An inline definition of external linkage (190a,
C99 6.7.4p3) defines no modifiable object of static storage duration, `static int n;` in its body
but not `static const int n`, and refers to no name of internal linkage, `sizeof g` included.
Whether a definition is one is known only at the file's end (6.7.4p7): every declaration of its name
at file scope is `inline` and none is `extern`, so `inline int f(void) { ... } int f(void);` makes
it an external definition, free of both rules. So what such a body holds is noted as it is checked,
and judged after the last declaration. A function declared `inline` at file scope with external
linkage is defined in the file (190b, C99 6.7.4p6), which GCC makes an error too: `inline int
f(void);` alone, `extern inline` or `inline` after a plain declaration; not `static inline`, nor
`inline` in a block.
Both rules ask about every declaration of a name at file scope. Each question read the whole file
until step 300; the kernel's headers declare tens of thousands of names, so they took 70% of chk's
time on the kernel. Now, at the file's end, each function declared there is linked to the last
declaration of its name, `latest`, from which `redeclares` reaches the rest.
`check()` runs after `parse()`, so `--dump-ast` and plain `chk` report its errors alike.

A pass over the tree after parsing, with a symbol table (the parser's name table, grown up), a tag
table and types. It reports what the grammar allows but C doesn't. The parser defers each of these
on purpose: AGENTS.md keeps it to grammar. Every check the phase owes, by topic; a design section
named in a heading explains why the parser leaves that group. Each was checked to be accepted
today.

None is left: every check listed here has been made. A check found missing later goes here,
under its topic.

### Safe C checks (later)

Not planned yet: an idea for after the semantic phase. Safe C (https://safe-c-project.github.io/)
is a checked subset of C with annotations: owned pointers that are moved and must be freed,
borrows that can't outlive what they borrow, nullable pointers that must be checked, locals set
before they are read, bounds carried by pointer types, and `__unsafe` blocks that lift the rules.
It is a fork of Clang, and it also checks some things at run time: chk generates no code, so it can
only take on the compile-time checks. A bounds check is then either proven or rejected.

By difficulty:

1. Over the tree, with types only: parsing the annotations (`_Owned`, `_Nullable`,
   `__counted_by(n)`, ...) as qualifiers, like `restrict`; `__unsafe` blocks; banned library
   functions (`strcpy`, `gets`, ...); limited casts; no pointers in untagged unions; a constant
   index outside an array.
2. Flow checks, one dataflow pass each over a control-flow graph: a local read before it is set,
   a nullable pointer used before it is checked (`if (p)` refines the state), and ownership of
   locals (moved, freed, still owned at the end, freed twice, used after it was freed).
3. Borrows and lifetimes, ownership through struct members (`_Take`), proving bounds such as
   `i < n`, and checking that every file declares a shared function with the same annotations.

The representation, decided when we get there:

- No SSA to start with. Each check in tier 2 tracks a few states per variable (for example set,
  not set, maybe) and merges them where paths join, until nothing changes. That needs only a
  control-flow graph. Clang does its own such checks on a graph whose blocks hold the tree's
  statements, and chk can do the same with its AST nodes.
- Borrows (tier 3) are easier on a lowered form, like Rust's MIR: simple statements, explicit
  temporaries, and places such as `x`, `x.f` and `*p`. That form is still a control-flow graph,
  not SSA.
- SSA pays off only for proving bounds, which needs value ranges. It comes last, if at all.
