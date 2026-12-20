/* An array's elements are complete: an array of arrays gives every size but the outermost, which [*] may stand for. */
typedef int T[];
int a[][2] = { 1, 2, 3 };               /* the outer size counted: int [2][2] */
extern int b[][3];
int (*p)[][3];                          /* a pointer to an array of unknown size, of int [3] */
T *q;                                   /* and through a typedef */
void f(int x[][*]);                     /* [*] is a size, known when f runs */
void g(int n, int x[][n]);
