/* Case values are constants, compared once converted to the controlling expression's promoted type. */
enum { RED };

int g(int i, long l, unsigned char uc)
{
    switch (l) {
    case -1:                    /* long has room for both */
    case 0xffffffff:
        break;
    }
    switch (uc) {               /* promoted to int: 256 is not 0 */
    case 256:
    case 0:
        break;
    }
    switch (i) {
    case 10:
        switch (i) {
        case 10:                /* an inner switch has cases of its own */
            break;
        }
        break;
    case 0 && 1 / 0:            /* 0: the division is never evaluated */
    case 1 || (2, 3):           /* 1: nor is the comma, which may be there */
        break;
    case -1 >> 1:               /* -1: GCC's right shift keeps the sign */
    case 'a':
    case 'ab':                  /* GCC's: ('a' << 8) | 'b' */
    case (char) 200:            /* -56 where char is signed */
    case 4294967295u + 3:       /* 2: unsigned arithmetic wraps */
    case -65536 * 32768:        /* the least int, which int holds though its negation doesn't */
    case (-2147483647 - 1) / 2: /* -1073741824: dividing the least int by 2 is fine */
        break;
    case RED + 5:               /* an enumerator is a constant: its value comes with a later step */
    case sizeof (int):          /* and so is sizeof, with the layout of types */
    case (int) 3.5:             /* and a floating constant cast to an integer */
    case 1 ? 8 : 9:             /* ?: waits for its type */
        break;
    }
    return 0;
}
