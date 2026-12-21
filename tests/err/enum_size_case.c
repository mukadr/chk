/* expect: case value 4 is already used on line 7 */
/* The size of an enum is its integer type's, so it is compared with other case values. */
enum E { A };
int f(int v)
{
    switch (v) {
    case 4:
    case sizeof (enum E):
        return 1;
    }
    return 0;
}
