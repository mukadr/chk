/* A union is written like a struct: the same specifier, with union for struct. */
union U;                    /* declares only the tag: a union node */

union Value {
    int i;
    double d;
    char *s;
};

struct Token {
    int kind;
    union {                 /* untagged and nested, as in a struct */
        long n;
        struct { char *start; int len; } text;
    } as;
};

typedef union { float f; unsigned u; } Bits;
const union Value *pv;      /* qualifiers go with a union too */

int main(void)
{
    union Value v;
    Bits b;

    return sizeof (union U *) + sizeof v + sizeof b;
}
