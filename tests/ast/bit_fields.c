/* A bit-field gives a member's width in bits; the width is the field's child. */
struct Flags {
    unsigned ready : 1, mode : 3;   /* several bit-fields in one declaration */
    int : 0;                        /* no name: padding, with no declarator at all */
    signed delta : 4;
    unsigned : 2 + 1;               /* the width is a constant-expression, kept as written */
    int count;                      /* an ordinary member among them */
    unsigned a : 2, b;              /* a bit-field and a member in one list */
};

int main(void)
{
    struct Flags f;

    f.mode = 5;
    return f.ready;
}
