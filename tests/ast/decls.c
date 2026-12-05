/* Every kind of external declaration, in source order. */
int x;

/* Unnamed parameters have a type but no name. */
int add(int, int);

/* A prototype has no block; the definition of the same function does. */
int sub(int a, int b);
int sub(int a, int b) { }

/* (void) is one unnamed parameter of type void; () has no parameters at all. */
void none(void);
int old();

int y;
