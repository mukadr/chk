/* C99 designators name the element or member an initializer is for. */
struct Point { int x, y; };
struct Line { struct Point a[2]; int width; };

struct Point p = { .y = 1 };                /* a member */
int squares[4] = { [1] = 1, [3] = 9 };      /* an element; the index is a constant-expression */
int m[2][2] = { { 1, 2 }, { [1] = 4 } };    /* in an inner list too */
struct Line l = {
    .a[1].y = 5,                            /* a chain goes into nested members and elements */
    .width = 2,
};
struct Point mixed[2] = { { 1, 2 }, [1] = { .x = 3 } };    /* designated and plain items mix */
int next[3] = { [1] = 1, 2 };               /* the 2 goes on from [1]: it is for [2] */
int sized[] = { [2 + 1] = 0 };

int main(void)
{
    struct Point q = { .x = p.y, .y = -1 };     /* in a block, with any assignment-expression */

    return q.x;
}
