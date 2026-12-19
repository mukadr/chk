/* Where break and continue are allowed: the semantic phase checks what they are inside. */
int f(int n)
{
    int i;

    switch (n) {
    case 1:
        break;          /* a switch is enough for break */
    default:
        if (n > 9)
            break;      /* however deep inside the switch it is */
    }
    for (i = 0; i < n; i++) {
        switch (i) {
        case 2:
            continue;   /* not for the switch: it goes on with the for around it */
        }
    }
    do
    again:
        break;          /* a label in a loop's body is still in the loop */
    while (0);
    return i;
}
