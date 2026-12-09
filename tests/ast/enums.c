/* An enum lists named constants; a value, when given, is a constant-expression. */
enum Color { RED, GREEN = 5, BLUE = GREEN + 1 };    /* a value may use an earlier one */
enum Color c;
enum { LOW, HIGH } level;   /* untagged, with a variable */
enum Color;                 /* the tag alone */
typedef enum { NO, YES } Bool;
const enum Color *pc;

struct Light {
    enum { OFF, ON } state; /* defined in a struct's body, like a nested struct */
    unsigned brightness : 7;
};

enum Color pick(enum Color, Bool);

int main(void)
{
    enum Dir { UP = -1, DOWN = 1 } d;

    d = (enum Dir) 1;
    return sizeof (enum Color) + d;
}
