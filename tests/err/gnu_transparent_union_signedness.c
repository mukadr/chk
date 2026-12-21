/* options: -std=gnu11 */
/* expect: argument 1 of 'take' mixes types that don't convert to each other */
/* A pointer member takes no pointer whose type differs in signedness, as GCC has it, though an assignment would. */
typedef union { const char *s; long l; } text __attribute__((transparent_union));
void take(text);
unsigned char *bytes;
void f(void) { take(bytes); }
