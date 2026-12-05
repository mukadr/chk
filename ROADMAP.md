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

## Planned

The order of the phases below is still open, except for one rule:
**pointers must come before typedef, and typedef before casts.**

### Remaining expression operators

These are quick additions that use only the existing patterns (one function per precedence level).

- bitwise `&`, `^`, `|`, which sit between equality and `&&`
- shifts `<<`, `>>`
- conditional `?:`, which is right associative
- the comma operator; arguments stay `assignment-expression`
- `++` and `--`, both prefix and postfix
- compound assignment: `+=`, `-=`, `*=`, …

### AST

- Turn the `int lvalue` return value of the expression functions into AST nodes.
- Add `chk --dump-ast`, with golden `.expected` files next to the tests.
- These tests can check precedence and associativity, which accept/reject tests cannot.

### More types and literals

- `char`, `short`, `long`, `unsigned`, `signed`, and combinations such as `unsigned long`
- character constants and string literals, including escape sequences
- hex and octal numbers, and suffixes such as `10L` and `10u`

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

- arrays, structs, unions and enums
- `switch`, `case`, `default`, `goto` and labels
- global initializers, and function declarations inside a block
- semantic checks:
  - undeclared names
  - `void x;`
  - `break` outside a loop
  - parameter rules
  - type checking
