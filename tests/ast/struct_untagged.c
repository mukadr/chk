/* A struct with a body needs no tag, and a body may define another struct. */
struct { int x, y; } point, *pp;            /* untagged: the type has no name to print */
typedef struct { char *s; int n; } Str;     /* the usual way to name one */
Str str;

struct List {
    struct Node {           /* a struct defined in a body comes before the field that uses it */
        int value;
        struct Node *next;
    } *head;
    struct { int a, b; } pair;              /* untagged, and nested */
    struct Node *tail;      /* the tag used again: no new node */
};

int main(void)
{
    struct { char c; } local;

    return (int) sizeof (struct { int z; });
}
