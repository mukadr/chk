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

## Planned

The order of the phases below is still open, except for one rule:
**pointers must come before typedef, and typedef before casts.**

### Pointers (next)

**Design: a type is a small struct.** A pointer type is built on top of another type, so the
`enum type_kind` becomes the `kind` of a `struct type`:

```c
struct type {
    enum type_kind kind;    /* TY_PTR for a pointer */
    struct type *base;      /* TY_PTR: the type pointed to */
};
```

- The types in `type.h` and `type.c`, a new module: the dump and, later, the semantic phase use
  them, not only the parser.
- `type_basic(TY_INT)` returns one shared, static `struct type` per basic kind; `pointer_to(t)`
  allocates a new one. Like nodes, types are never freed.
- A node's `type` becomes a `struct type *`; NULL replaces `TY_NONE` as "no type".
- The dump spells a type the way C declares it, stars next to the name: `var int **pp`,
  `func char *name`, and `param int *` for an unnamed parameter.
- `*` belongs to the declarator, not to the type specifiers: in `int *a, b;` only `a` is a
  pointer. This is why step 43 gives each declarator its own `var` node with its own type.

Steps:

- **41a: refactor.** `struct type` in `type.h`/`type.c`, nodes point to one, `TY_NONE` goes.
  The dump doesn't change, and the existing ast tests show it. (A refactor with no new test.)
- **41b: `*` in declarators.** `declarator: '*'* identifier`, for variables, parameters
  (`abstract-declarator: '*'*` when unnamed) and function return types: `int *f(void)`.
  Tests: `ast/pointers` (`int **pp`, `void *p`, `char *name(int *)`).
- **42a: unary `*`.** Dereference, at the unary level. `*p` is an lvalue, so `*p = 1` and
  `(*p)++` are valid: `is_lvalue` grows a second case. Tests: `ast/deref` (`*p++` is
  `*(p++)`, `**pp = 1`), `err/deref_assign_not_lvalue` (`*p + 1 = 2`).
- **42b: unary `&`.** Address-of, at the unary level. Its operand must be an lvalue, like `++`:
  `&1` is an error. `a & b` stays binary: a unary operator can only start an operand. Tests:
  `ast/address_of` (`&x`, `*&x`, `a & &b`), `err/address_of_constant`.
- **43: several declarators.** `int a, *b, c = 1;` makes three `var` nodes, each with its own
  type, for globals and locals alike. `err/init_comma` now fails differently: after the comma
  the parser expects a declarator, so its message changes to `expected identifier, found '2'`.
  Tests: `ast/declarators` (including `int *a, b;`, where only `a` is a pointer).
  A function declarator in a list (`int x, f(void);`) waits for block-scope function
  declarations, listed under Later.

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
- the type qualifiers `const` and `volatile`, including after a `*`: `int *const p`
- arrays, structs, unions and enums
- `switch`, `case`, `default`, `goto` and labels
- global initializers, and function declarations inside a block or in a declarator list
- semantic checks:
  - undeclared names
  - `void x;`
  - `break` outside a loop
  - parameter rules
  - type checking
