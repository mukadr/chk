/* A macro may be defined again the same way. Spacing between the parameters is not part of the definition. */
#define ADD(a,b) a + b
#define ADD( a , b ) a + b
#define ADD(a, b)   a   +   b   /* in the body, how much space doesn't matter, only whether there is any */
#define LOG(f,...) f(__VA_ARGS__)
#define LOG(f, ...) f(__VA_ARGS__)
int x = ADD(1, 2);
