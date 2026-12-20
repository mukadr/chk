/* options: -std=gnu11 --target=i386-linux */
/* On i386, _Float64x has long double's format, and _Float128 more precision. */
_Float64x d; _Float128 e; long double h;
int ld = _Generic(h + d, long double: 1);
int wider = _Generic(h + e, _Float128: 1);
