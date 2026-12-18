/* __builtin_offsetof(T, m), which <stddef.h> makes offsetof(T, m) into, takes a type and a member. */
struct Point { int x; int y; };
struct Shape { int kind; struct Point corners[4]; };
unsigned long y = __builtin_offsetof(struct Point, y);
unsigned long c = __builtin_offsetof(struct Shape, corners[2].y);   /* a path into nested members */
typedef struct Shape Shape;
unsigned long k = __builtin_offsetof(Shape, kind) + 1;              /* a typedef name will do */
char pad[__builtin_offsetof(struct Shape, corners[1 + 1])];         /* the dump prints it back */
int f(int i)
{
    return __builtin_offsetof(struct Shape, corners[i].x);          /* any expression as an index */
}
