/* A typedef with no declarator declares only its tag or its enumerators, as the same declaration without typedef would. */
typedef struct S;                       /* the tag S; the typedef is of no use, as GCC warns */
typedef struct S { int x; };            /* S, with its members */
typedef union U { int i; double d; };
typedef enum E { RED, GREEN };          /* the tag E and its enumerators */
typedef enum { BLUE };                  /* no tag, but an enumerator */
struct S s = { GREEN + BLUE };
union U u;

void f(void)
{
    typedef struct T;                   /* in a block, a new T */
    struct T *p = 0;

    (void) p;
}
