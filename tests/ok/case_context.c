/* case and default may be anywhere in a switch's body, however deep. */
void copy(char *to, char *from, int count)
{
    int n = (count + 3) / 4;

    switch (count % 4) {        /* Duff's device: the cases are inside the do loop */
    case 0: do { *to++ = *from++;
    case 3:      *to++ = *from++;
    case 2:      *to++ = *from++;
    case 1:      *to++ = *from++;
            } while (--n > 0);
    }
}

int sign(int x)
{
    switch (x > 0) {
    case 1:
        return 1;
    default:
        if (x == 0) {
            {
            default2:           /* an ordinary label, not a default */
                return 0;
            }
        }
    }
    return -1;
}
