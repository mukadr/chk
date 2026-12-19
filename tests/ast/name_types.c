/* A name in an expression has the type of what it names. */
enum { RED, GREEN };
struct point { int x, y; };
typedef unsigned long size;

const int limit = 10;
int table[4];
struct point origin;
size count;

int sum(int a[], const int n, int m[const 3], int pick(int), ...);
int old();

int sum(int a[], const int n, int m[const 3], int pick(int), ...)
{
    a;                          /* an array parameter is a pointer: int * */
    n;                          /* its qualifiers stay: const int */
    m;                          /* qualifiers in its brackets go on the pointer */
    pick;                       /* a function parameter is a pointer to one */
    limit;
    table;                      /* an array is an array here: a later operator converts it */
    origin;
    count;                      /* a typedef name is the type it stands for */
    GREEN;                      /* an enumerator is an int */
    sum;                        /* a function, with its prototype */
    old;                        /* and one without */
    return 0;
}
