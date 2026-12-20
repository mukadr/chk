/* options: -std=gnu11 --target=aarch64-linux */
/* On aarch64, long double is IEEE's quadruple precision, _Float128's format: of one format, the _FloatN wins, and long double wins over _Float64x. */
_Float64x d; _Float128 e; long double h;
int n = _Generic(h + e, _Float128: 1);
int nx = _Generic(h + d, long double: 1);
