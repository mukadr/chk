/* C99: _Complex, with float, double or long double, in any order. */
float _Complex a;
double _Complex b;
long double _Complex c;
_Complex double d;                  /* _Complex first: it names no type until the double comes */
long _Complex double e;             /* nor does long _Complex */
const _Complex float *p;
typedef int T;

int main(void)
{
    _Complex float T;               /* T is the declarator's name here, not the type: it hides it */

    return (int) sizeof (_Complex long double);
}
