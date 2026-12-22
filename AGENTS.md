# AGENTS.md

Guidance for anyone (human or AI agent) working on chk.

## What chk is

chk is a small C frontend, built as a **learning project**. It started with C89 and is growing
toward C99 and newer standards. It has four parts:

- `scanner.c`: turns source text into tokens.
- `pp.c`: the preprocessor. It takes the scanner's tokens, carries out the directives and expands
  the macros, and gives the parser the tokens of the program.
- `parser.c`: a recursive-descent parser with one token of lookahead.
- `sema.c`: the semantic phase, a pass over the parser's tree that checks what the grammar can't.

`chk file.c` exits 0 if it accepts the file. Otherwise it prints `file:line:col: error: ...` and exits 1.
`chk --dump-ast file.c` also prints the syntax tree (`ast.h`, `ast.c`). `--parse-only` stops after the parser,
without the semantic phase.
`chk -E file.c` prints the tokens after preprocessing instead, and `-I dir` adds a directory to look for
included files in. `-D name[=value]` and `-U name` define and undefine macros, and
`-include file` reads a file first, as GCC's do. `-fmax-errors=N` stops after N errors, not 20; 0 is no limit.
`--target=NAME` names the machine the program is for, one of those in `target.c`; without it,
chk takes the machine it was built on.

Scope decisions:

- chk is written in **C11**, and is built with `-std=c11 -Wall -Wextra -pedantic`. That is about
  chk's own code. It was C89 until step 297, and C99 until step 306; its style stays C89's (see
  "Code style"), and it uses what C99 added for its types, such as `long long`, and C11's anonymous
  structs and unions.
- chk *parses* C99, which includes C89, and newer standards may be added. It accepts one C,
  whatever `-std=c..` names. A check that only C89 makes, such as `'long long' is not C89`,
  went away when its C99 feature was added. See ROADMAP.md, "C99 design".
- GNU C, GCC's dialect, is the one other language: `-std=gnu..` turns it on, for the Linux kernel. It
  defines `__GNUC__`, adds GCC's syntax and relaxes what GCC relaxes; C stays the default, and its
  rules don't change. See ROADMAP.md, "Linux kernel design".
- chk reads C source as written, with its directives and macros: see ROADMAP.md, "Preprocessor design",
  for how, and for what it doesn't do yet. In C, it parses the few GCC extensions that the system
  headers need, and no others: see ROADMAP.md, "System headers design".
- The parser is building up a tree (AST) step by step. See ROADMAP.md for the node design and which parts are covered so far.
- The parser checks grammar only. Questions of meaning, such as undeclared names or `break` outside a
  loop, are left for the semantic phase, `sema.c`. ROADMAP.md, "Semantic phase", lists every check it owes:
  when a step leaves a check for that phase, add it there.

## The baby-step workflow

Every change is small enough to read in one sitting.

1. **One step, one commit.** A step adds one feature: a token, a grammar rule, an operator level. If a step turns out to have two separate ideas, split it (`step 17a`, `step 17b`). A refactor or a tooling change gets its own commit, and a step number like any other step.
2. **Every step adds a corpus test.** Add at least one `tests/ok/*.c` or `tests/ast/*.c`, and a `tests/err/*.c` when there is a natural error to show. An `ast` test is also accepted input, so it needs no `ok` twin; prefer it when the tree shows something worth checking, such as precedence.
3. **Build and test before showing anything:** `make && make test`. The build must have no warnings and every earlier test must still pass.
   `make selfcheck` must pass too: chk checks its own source files, with the system headers.
   So must `make msan` where Clang is installed: it runs the corpus and chk's own source files through chk built with MemorySanitizer, which reports a read of memory that was never set, such as a struct field nothing initialized. Such a read can pass every other test by chance.
4. **Make sure a new test can actually fail.** When a test guards a subtle case, check that it fails without the fix. For example, the `int in;` test was checked against a scanner without the keyword-length check.
5. **Show the full diff and explain it.** The explanation covers what changed, the grammar rule it implements, and what is worth noticing (precedence, associativity, why a check is needed).
6. **Wait for review.** Commit only after the change is approved. Never batch several steps into one commit.
7. **Commit messages:**
   - Steps, refactors and tooling changes included: `step N: <what it does>`, e.g. `step 14: relational and equality operators` or `step 27: expression functions return AST nodes`.
   - Changes to the docs only (ROADMAP.md, AGENTS.md): a short imperative line, e.g. `ROADMAP.md: plan the AST phase`.

ROADMAP.md lists the finished and planned phases, along with the design decisions behind them (e.g. typedef names are resolved by the parser, not the scanner). Update it when a phase is finished or a plan changes.

## Code style

The style is also recorded in `.editorconfig`.

- **K&R braces.** A function's opening brace goes on its own line. For `if`, `while`, `switch` and the like, the opening brace stays on the same line.
- **4-space indent.** `case` labels line up with their `switch`. Use tabs only in the Makefile.
- **Lines are at most 120 columns.** If an expression or condition fits in 120 columns, keep it on one line; don't wrap at 80.
  When it doesn't fit, break after an operator, not before it: end the line with `||` or `&&` (or whichever binary operator it is), and indent the next line by 4 more spaces.
- Write C11 in C89's style:
  - Use only `/* */` comments.
  - Declare locals at the top of a block, separated from the code by a blank line. No declarations inside `for (...)`.
  - No trailing comma after the last enumerator. Of what C99 added, use its types, such as `long long`, and not
    `stdbool.h`, `inline`, designated initializers, compound literals or `//` comments.
  - Of what C11 added, use anonymous structs and unions, to share a struct's space between fields that are never
    used together, such as those of different kinds of node, and nothing else.
- Use `size_t` for lengths and sizes.
- Shared helpers live in `chk.h`, e.g. `ARRAY_SIZE(a)`. Don't write `sizeof(a) / sizeof(a[0])` by hand.
- Memory that lives until chk exits (nodes, types, symbols) comes from `alloc()` in `alloc.h`: zeroed, and never freed.
  Use `malloc` and `free` only for memory that is freed or resized.
- Compare a keyword with `strncmp(name, start, len) == 0 && name[len] == '\0'`, not `strlen` + `memcmp`.
- Pass `(unsigned char)` to `<ctype.h>` functions. The `is_digit` and `is_ident_*` helpers do this.

## Scanner conventions

- `next_char()` is the only place that moves the scanner forward, and it keeps line and column up to date.
- `next_token()` records the token's start, line and column **before** consuming it. The length is computed once at the end, as `s->cur - t.start`.
- `scan_error()` returns: the scanner makes what token it can of the text, and goes on.
- Comments count as whitespace and are skipped in `skip_whitespace()`.
- Keywords are found by `keyword_or_ident()` after an identifier has been scanned. It reads the word's letters in turn,
  a `switch` or an `if` on each, until one keyword is left, and `ends()` compares the rest. A new keyword needs three things:
  - its kind in the `enum token_kind` in `scanner.h`, in alphabetical order
  - a branch in `keyword_or_ident()`, under the letters that tell it from the keywords it shares a start with, and a
    use in `tests/ok/keywords.c`, which uses each keyword and fails if one is read as a name
  - its name in `token_name()`, in alphabetical order
- Two-character punctuators work like this: consume the first character, then call `match(s, c)` to take the second one if it's there. The longest token always wins.

## Parser conventions

- Every `parse_*` function has the grammar rule it implements in a comment above it:
  - `x?` means optional.
  - `x*` means zero or more.
  - Quoted text such as `'return'` is a literal token.

  Change the comment and the code together.
- Helpers:
  - `accept(p, kind)` consumes the token if it matches and returns 1, otherwise 0.
  - `expect(p, kind)` must match, or it reports an error.
  - `expected(p, "what")` reports `expected <what>, found '<token>'`.
  - `error(p, fmt, ...)` reports at the current token, and returns. The current token is then an end of file, until
    `recover()`: it matches nothing, so `accept()` and `expect()` fail without a word and every loop ends. After an
    error, a `parse_*` function needs no special care but to return a node or a type that its caller can use, not NULL.
  - `p->prev` is the token consumed last, e.g. the operator right after an `accept()`.
- Optional parts:
  - When the part is a single token, use a bare `accept()` (e.g. an optional name).
  - When the part can start with many different tokens, check that the current token is not the one that would follow it instead (e.g. `if (p->tok.kind != TOK_SEMI) parse_expression(p);`).
- **Binary operators:** one function per precedence level, as `lower (op lower)*` with a `while` loop. The loop gives left associativity. A level only calls the level directly below it.
  Save the operator (`op = p->prev`) in its own statement: C doesn't fix the order in which a call's arguments are evaluated, so `new_op(..., p->prev, n, parse_x(p))` may read `p->prev` after `parse_x` has moved it on.
- **Prefix operators and assignment:** these use right recursion, and so associate to the right.
- **Expression nodes:** every `parse_*_expression` returns the node it built. Parentheses make no node of their own. Whether an operand can be assigned to, an lvalue, is for the semantic phase: see ROADMAP.md, "Lvalue design".
- **Lists of items:** the loops over declarations, block items and members call `begin_item()` before each and
  `recover()` after one that failed, which skips to where the next may begin.
- **`parse_statement`:** a `switch` on the first token. A case that recognizes its keyword calls `advance()` itself. Expression statements are the `default:`.
- **Error messages:** prefer a clear one when the parser knows what the user meant, e.g. `a function can't be defined inside another function`.

## Semantic phase conventions

- `error_at(tok, fmt, ...)` reports, and returns 0 for a check to return: a check that can fail returns 1 if all is
  well, and reports no second error about the same thing.
- A declaration whose type has an error gets the error type with `fail_type(n)`, after the error.
- An expression with an error has `etype` NULL. Whoever reads an operand's `etype` must expect that, and say nothing.

## Tests

- `tests/ok/*.c` must be accepted and `tests/err/*.c` must be rejected. Run them with `make test`, which uses `tests/run.sh`.
- `tests/ast/NAME.c` are golden tests: the output of `chk --dump-ast` must match `tests/ast/NAME.expected` exactly.
- `tests/pp/NAME.c` are golden tests too: the output of `chk -E` must match `tests/pp/NAME.expected` exactly.
- `tests/target/NAME.c` depend on the machine, so they have no `.expected`: `chk -E` must print what the compiler
  that built chk prints with `-E -P` (`$CC`, or `cc`), blank lines aside.
- The runner gives every test `-I tests/include -I tests/include/next`: they hold headers any test can include
  with `<file>`, and the second is the directory after the first, for `#include_next`. A header only one test
  needs goes next to it, e.g. in `tests/pp/include/`; it ends in `.h`, so it is not a test itself.
- An `ok`, `err`, `ast` or `pp` test may give chk options in a comment, e.g. `/* options: --target=i386-linux */`.
- The runner also sets `SOURCE_DATE_EPOCH`, so that `__DATE__` and `__TIME__` are the same in every run.
- Every `tests/err/*.c` starts with a comment naming the error it expects, e.g. `/* expect: expected ';', found '}' */`.
  - chk's output must contain that text, so the test fails if the file is rejected for the wrong reason.
  - Give the message only, without the line and column.
  - chk goes on after an error, so a test may expect several, each in a comment on a line of its own. The test
    fails if chk prints more errors than it expects: one that only follows from another is a bug.
  - An err test with no `expect` comment counts as a failure.
- Corpus files (every `.c` and `.h` under `tests/`) are test input. Keep them exactly as they are, byte for byte. `.editorconfig` turns off whitespace trimming for them.
- An `ok` test should only use features that already exist. If a construct is grammatically valid C but not supported yet, leave it out until its step. Don't put it in an `err` test.
- Prefer tests whose comments say *why* a case is interesting, e.g. "the else belongs to the inner if".
