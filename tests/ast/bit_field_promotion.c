/* options: --target=x86_64-linux */
/* A bit-field promotes by its width: to int where an int holds all its values, to unsigned int at int's width, and a wider one keeps its type. */
enum E { A, B };
struct S {
    unsigned u3 : 3;
    unsigned u32 : 32;
    int i5 : 5;
    _Bool b : 1;
    enum E e : 2;
    unsigned long l32 : 32;             /* a wider type, at int's width: unsigned int */
    long sl32 : 32;                     /* and signed: int */
    unsigned long l40 : 40;             /* wider than int: its own type, as Clang has it */
} s, *p;

void f(void)
{
    +s.u3;                              /* int, though the field is unsigned */
    s.u3 < -1;                          /* so a signed comparison, which is false */
    s.u3 + 0u;                          /* the usual conversions go on from int */
    -s.u32;                             /* unsigned int: an int can't hold all its values */
    ~s.i5;
    s.b + s.e;
    +s.l32;
    +s.sl32;
    +s.l40;
    p->u3 << 1;                         /* through -> too; a shift has the promoted left operand's type */
    1 ? s.u3 : s.u3;                    /* ?: promotes both */
    (0, s.u3);                          /* a comma doesn't: unsigned int */
    s.u3 = 7;                           /* nor does an assignment, whose type is the field's */
}
