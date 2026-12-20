/* options: --target=x86_64-linux */
/* Plain char is signed on x86-64, so (char) 255 is -1, and the two cases differ; with -funsigned-char they clash. */
int f(int x)
{
    switch (x) {
    case 255:
    case (char) 255:
        return 1;
    }
    return 0;
}
