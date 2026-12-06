# chk

A small C89 frontend, written in C89 as a learning project.
It reads a preprocessed C file and either accepts it or reports the first syntax error.

## Build and run

```sh
make
./chk file.c              # exit 0 if accepted, else file:line:col: error: ...
./chk --dump-ast file.c   # also print the syntax tree
make test                 # run the corpus in tests/
```

## Docs

- [AGENTS.md](AGENTS.md): how to work on chk (workflow, code style, conventions)
- [ROADMAP.md](ROADMAP.md): finished and planned phases

## License

MIT, see [LICENSE](LICENSE).
