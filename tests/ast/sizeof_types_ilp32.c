/* options: --target=i386-linux */
/* On i386, size_t is an unsigned int. */
int a[3];

void t(void)
{
    unsigned z = sizeof a + sizeof (long);
}
