/* expect: 'a' is declared as an array of functions */
/* expect: the first is on line 20 */
/* expect: 'F' is declared as an array of functions */
/* expect: 'v' has type void */
/* expect: an array size must be greater than zero, not -1 */
/* expect: member 'm' is declared twice in one struct */
/* expect: 'inner' has incomplete type 'struct Never' */
/* expect: a bit-field's width can't be negative */
/* expect: is defined twice in one scope */
/* expect: tag 'S' is declared as 'struct' on line 31, not 'union' */
/* expect: 'enum Late' is used before its enumerators */
/* expect: static assertion failed: "goes on" */
/* expect: parameter 'p' has incomplete type 'struct Never' */
/* expect: 'late' has incomplete type 'struct Never' */
/* expect: an array size must be greater than zero, not -2 */
/* expect: 's' is declared twice in one scope */
/* chk goes on after an error in a declaration: what it declares has no known type, and no use of it is an error */
int (a[3])(void);
int *use_a = a;
int twice;
char *twice;
int use_twice(void) { return twice + *twice; }
/* a typedef's error is reported once, not where the name is used */
typedef int F[3](void);
F f;
F *g(F *x);
static void v;
int negative[-1];
int use_negative(void) { return negative[0]; }
typedef int Known;
struct S {
    int m;
    char m;
    struct Never inner;
    int width : -2;
    Known fine;
};
int use_member(struct S *s) { return s->inner + s->fine; }
struct S { int other; };
union S *u;
enum Late e;
enum Late e2;
enum Late { LATE };
_Static_assert(0, "goes on");
int definition(struct Never p) { return p; }
struct Never late;
int size_of_parameter(int a[-2]);
int call = 1 ? 1 : size_of_parameter("any type will do");
int parameters(struct S *s, int s) { return s->fine; }
