/* C99: _Bool, a basic type of its own. */
_Bool done;
const _Bool yes = 1;
_Bool *flags, table[4];
_Bool is_even(int n);

int main(void)
{
    _Bool b = is_even(4);
    return (int) b + (int) sizeof (_Bool) + (_Bool) 2;
}
