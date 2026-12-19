/* options: --target=aarch64-linux */
/* A plain char is unsigned on aarch64, so '\xff' is 255, not -1. */
int g(int x)
{
    switch (x) {
    case '\xff':
    case -1:
        break;
    }
    return 0;
}
