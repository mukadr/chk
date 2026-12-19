/* An array's element must be complete where the array type is written. */
struct S *pointers[3];          /* pointers are complete, whatever they point to */
struct S;

void f(void)
{
    struct S { int x; } a[2];   /* a block's own S, complete at its '}' */
    struct S (*p)[2] = &a;
    int n = sizeof (struct S[4]);
}

struct S { int y; };
void g(struct S a[]);           /* the file's S is complete from here on */
typedef struct S T[3];
