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

## AST design

- **One generic node struct:** `kind`, `type` (an `enum type_kind`), `tok` (the name, number or
  operator), child pointers, and `next` for lists. The struct gets a new field only when a step
  needs it. `type` becomes a real type, with a base and pointers, when pointers arrive.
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

## Planned

The order of the phases below is still open, except for one rule:
**pointers must come before typedef, and typedef before casts.**

### More types and literals (next)

**Design: a type is an enum, not a token.** `unsigned long` is two tokens, and so is `long
unsigned`, which means the same type. Step 36 replaces the node's `type` token with an
`enum type_kind` (`TY_NONE`, `TY_VOID`, `TY_CHAR`, …, `TY_ULONG`), and the dump prints its canonical
name. `TY_NONE` is 0, so a node without a type (`calloc` zeroes it) prints none. When pointers
arrive, the enum becomes the base of a real type.

The parser checks which specifiers may be combined, because C89 lists the valid sets in the
grammar's constraints: `short long` and `unsigned void` are errors, while `long unsigned int` is
fine. Each specifier is counted, and the counts are matched against the valid sets.

- **35: `char`.** A new keyword and type. Test: `ast/types` (a `char` variable, parameter and
  return type).
- **36: `short`, `long`, `signed`, `unsigned`, and combinations.** This is the step that adds
  `enum type_kind`; `type-specifier` becomes `type-specifier+`. The dump prints `unsigned long`
  for `long unsigned int`. Tests: `ast/type_combos`, `err/short_long`, `err/long_long` (C89 has
  no `long long`).
- **37: hex and octal constants.** `0x1F` and `017` are still `number` nodes, dumped as written.
  `08` is an error: 8 is not an octal digit. Tests: `ast/numbers`, `err/bad_octal`.
- **38: integer suffixes.** `u`, `l`, and both in either order and case. A number followed by
  any other letter or digit is an error: `123abc` gets "invalid suffix" rather than a confusing
  parse error. Tests: extend `ast/numbers`, `err/bad_suffix`.
- **39a: character constants.** `'a'`, as a new `char` node, dumped as written. Simple escapes
  `\n \t \v \b \r \f \a \\ \? \' \"`. Errors: an empty `''`, a missing `'`, a newline inside,
  an unknown escape such as `\q`. Tests: `ast/char_const`, `err/empty_char`,
  `err/unterminated_char`, `err/unknown_escape`.
- **39b: refactor.** `new_leaf` and `new_op` move from parser.c to ast.c, next to `new_node`.
- **39c: tooling.** The test runner prints chk's output with `printf`, not `echo`, which mangles backslashes.
- **39d: octal and hex escapes.** `'\0'`, `'\101'`, `'\x41'`, in a helper that string literals
  will share. Test: extend `ast/char_const`.
- **40a: string literals.** `"hi"`, a new `string` node, with the same escapes. An unterminated
  string is an error. Tests: `ast/strings`, `err/unterminated_string`.
- **40b: adjacent strings join.** `"a" "b"` is one string in C89. One `string` node keeps each
  piece, so the dump shows all of them. Test: extend `ast/strings`.

### Pointers

- `*` in declarators: `int *p;`, parameters, and return types such as `int *f(void)`
- unary `*` and `&`; `*p` can be assigned to, so `*p = 1` is valid
- several declarators in one declaration: `int a, *b;`. This is needed by `typedef int T, *P;`.

### Typedef and scopes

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

Sketched steps:

1. `typedef` at file scope. `typedef int T;` records `T`, and `T x;` is accepted. This needs the
   table with a single scope.
2. Block scopes. A typedef inside a block is visible there and nowhere else. err test:
   `{ typedef int T; } T y;`
3. Ordinary names hide typedefs. `int T;` in an inner scope makes `T = 1;` an expression statement.
4. Parameter scope. Parameter names hide outer typedefs inside the function body.
5. `typedef int T, *P;`: each name is registered as soon as its declarator is parsed.

### Casts and sizeof

These are the first constructs that cannot be parsed at all without the typedef table.

- `type-name`: a type such as `int`, `int *` or `T`, as used in casts and `sizeof`
- cast expressions `(type-name) expr`, with a test pair showing that `(T) - 1` is a cast while
  `(x) - 1` is a subtraction
- `sizeof expr` and `sizeof (type-name)`

### Later

- `float`, `double`, `long double`, and floating constants such as `1.5e3`
- arrays, structs, unions and enums
- `switch`, `case`, `default`, `goto` and labels
- global initializers, and function declarations inside a block
- semantic checks:
  - undeclared names
  - `void x;`
  - `break` outside a loop
  - parameter rules
  - type checking
