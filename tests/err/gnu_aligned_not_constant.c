/* options: -std=gnu11 --target=i386-linux */
/* expect: the alignment of 'aligned' must be an integer constant expression */
/* It must be known as the program is compiled. */
int n;
typedef int in __attribute__((aligned(n)));
