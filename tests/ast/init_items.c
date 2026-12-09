/* A '.' or '[' inside an item is not a designator: only one at the start of an item is. */
struct Point { int x, y; } p;
int a[2];

double d[2] = { .5, 1.5 };  /* .5 is a number: the scanner makes one token of it */

int main(void)
{
    int v[3] = { p.x, a[1], sizeof a[0] };

    return v[0];
}
