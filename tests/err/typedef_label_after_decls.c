/* expect: declarations must come before statements in C89 */
/* the label T: makes the block's statements start, so U y; comes too late */
typedef int T;
typedef int U;

int main(void)
{
T:
    ;
    U y;
}
