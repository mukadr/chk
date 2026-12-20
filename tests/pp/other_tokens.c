/* A character that is no other token, such as @ or `, is a preprocessing token of its own (C99 6.4): a macro for the assembler may hold one, and -E prints it. Only the parser rejects it. */
#define PUSH_SECTION(name) .pushsection name, "a", @progbits
PUSH_SECTION(.data) `quoted` \ x
#if 0
@ ` \ skipped
#endif
