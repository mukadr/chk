/* expect: invalid suffix "u" on floating constant */
/* u is for integer constants only: there are no unsigned floating types */
int main(void)
{
    double d;

    d = 1.5u;
    return 0;
}
