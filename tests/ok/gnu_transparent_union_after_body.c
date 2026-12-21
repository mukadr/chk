/* options: -std=gnu11 */
/* transparent_union after the union's '}' is the union's too, so a parameter of its type takes a member's type. */
union number { int *p; long l; } __attribute__((transparent_union));
void take(union number);
int *plain;
void f(void) { take(plain); take(5L); }
