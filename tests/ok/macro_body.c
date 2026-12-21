/* Both uses of the same body must see their own line, even through another macro. */
#define HERE (0 + __LINE__)
#define AGAIN HERE
int first[HERE == 4 ? 1 : -1];
int second[AGAIN == 5 ? 1 : -1];
