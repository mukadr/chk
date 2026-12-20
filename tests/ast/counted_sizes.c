/* An array of unknown size takes its size from its initializer: one more than the highest index filled. */
struct P { int x, y; };

int plain[] = { 1, 2, 3 };              /* 3 */
int designated[] = { [9] = 1, 2 };      /* 11: the 2 is [10] */
int back[] = { [5] = 1, [1] = 2 };      /* 6: the highest, not the last */
int flat[][2] = { 1, 2, 3 };            /* 2: the 3 starts flat[1] */
struct P points[] = { 1, 2, 3, 4, 5 };  /* 3 */
char text[] = "abc";                    /* 4, with the '\0' */
char braced[] = { "ab" };               /* 3 */
int wide[] = L"xyz";                    /* 4 */
int nested[][3] = { [1][2] = 7 };       /* 2 */
int a[3];
int a[] = { 1 };                        /* a is still an int [3], from before */
int sizes[sizeof plain / sizeof plain[0]];  /* complete, so sizeof takes it */

int f(void)
{
    int *p = (int []) { [4] = 1 };      /* an int [5] */

    return p[0] + (int) sizeof designated;
}
