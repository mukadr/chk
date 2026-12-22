# chk

A small C frontend, written in C11 as a learning project.
It reads a C file, runs its preprocessor directives and macros, parses it and checks its meaning, and
either accepts it or reports its errors.
It started with C89 and now parses C99; newer standards may follow. It also parses GNU C, GCC's dialect,
with the Linux kernel as the goal. See the roadmap.

## Build and run

```sh
make
./chk file.c              # exit 0 if accepted, else file:line:col: error: ...
./chk --dump-ast file.c   # also print the syntax tree
./chk --parse-only file.c # check the syntax only
./chk -std=gnu11 file.c   # parse GNU C
./chk -E file.c           # print the tokens after preprocessing
./chk -I dir file.c       # look for included files in dir too
make test                 # run the corpus in tests/
make selfcheck            # chk checks its own source files, with the system headers
make msan                 # the same tests with MemorySanitizer; needs Clang
```

## Docs

- [AGENTS.md](AGENTS.md): how to work on chk (workflow, code style, conventions)
- [ROADMAP.md](ROADMAP.md): finished and planned phases

## License

MIT, see [LICENSE](LICENSE).
