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
  - local declarations (only before statements, as C89 requires)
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
- **Each kind has its own suffix scanner.** An integer takes `u` and `l`, one of each; a floating
  constant at most one `f` or `l`. Anything else after the number is reported whole, e.g.
  `invalid suffix "u" on floating constant` for `1.5u`.
- **Hexadecimal floating constants are C99.** `0x1.5` is rejected: it scans as `0x1` and then `.5`.

## Qualifier design

- **A qualifier is a flag on a type**, not a type of its own: `struct type` gets a `quals` field,
  `Q_CONST | Q_VOLATILE`. `qualified(t, quals)` returns a copy of `t` with the flags added. It never
  changes `t` itself, because a basic type is one shared static and a typedef's type is shared by
  every use of the name.
- **Qualifiers in the specifiers are collected apart from the specifier sum.** They combine with
  any type and may come in any position, `const int` or `int const`, so the parser gathers them in
  their own mask and qualifies the type once the specifiers end. In C89 the same qualifier may not
  appear twice in one list, so `const const int` is an error (C99 allows it).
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
  check), and a qualifier repeated through a typedef: `typedef const int CI; const CI x;`.

## Planned

The order of the phases below is still open.

### switch, case, default and goto

The remaining C89 statements:

```
statement:
    ...
    'switch' '(' expression ')' statement
    'case' constant-expression ':' statement
    'default' ':' statement
    'goto' identifier ';'
    identifier ':' statement
```

Design:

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
  of lookahead.
- **Labels are a name space of their own**, with function scope: a label never hides a typedef
  name or a variable, so labels stay out of the typedef table. A typedef name can be a label too:
  `T: ;`. At the start of a block, a name followed by `:` begins a statement, not a declaration.
- **`goto` is a `goto` node** with the label's name in `tok`; a label is a `label` node with the
  name in `tok` and the statement in lhs.
- **What stays for the semantic phase:** `case` and `default` outside a switch (like `break`
  outside a loop), two `default`s in one switch, a duplicate label, and a `goto` to a label that
  doesn't exist.

Sketched steps:

1. `switch`, with a body like any loop's: `switch (x) { x = 1; break; }`, no labels yet.
2. `case` and `default`, including stacked labels, `case 1: case 2:`, and a label that is not the
   first statement of the body. err test: `case x = 1:`, an assignment is not a
   constant-expression.
3. `goto`. Without labels it is already grammatical: `goto out;`. err test: `goto 1;`.
4. `peek(p)`, a tooling step: the second token of lookahead, with no use yet beyond a comment.
5. Labeled statements, `out: return 0;`, a label on an empty statement, `out: ;`, a typedef
   name as a label, and a label as the first statement of a block. err test: a label with no
   statement, `{ out: }`.

### Later

- structs, unions and enums
- initializers for globals
- semantic checks:
  - undeclared names
  - `void x;`
  - `break` outside a loop
  - parameter rules
  - type checking
