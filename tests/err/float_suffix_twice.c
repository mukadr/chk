/* expect: invalid suffix "fl" on floating constant */
/* a floating constant takes one suffix at most, unlike an integer's ul */
int main(void)
{
    double d;

    d = 1.5fl;
    return 0;
}
