/* A comma may follow the last initializer in a brace list; the dump doesn't show it. */
int a[3] = { 1, 2, 3, };
int m[2][2] = {
    { 1, 2, },              /* in an inner list too */
    { 3, 4 },
};
int one[1] = { 1, };        /* even after a single one */
