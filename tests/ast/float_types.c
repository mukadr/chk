/* float, double and long double: the floating types, in any order like the others. */
float f;
double d;
long double ld;
double long dl;             /* long double: the order doesn't matter */
float *fp, fa[2];
double (*dfn)(float, long double);
int floating;               /* starts like a keyword, but is an identifier */

double area(double w, double h);

int main(void)
{
    float x;

    x = (float) sizeof (long double);
    return (int) x;
}
