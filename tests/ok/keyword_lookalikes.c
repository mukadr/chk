/* Names that start like a keyword, are one of its prefixes, or differ from it in one letter: each is a name, as the scanner reads a word's letters only until no keyword fits. */
int d, de, defaults, dou, doubles, do_, iff, i, in, inl, inlines, int8, intx;
int c, ca, cases, ch, chars, co, con, cons, consts, contin, continues, conts;
int r, re, reg, registers, res, restricts, ret, returns, retrun;
int s, si, sig, signedx, siz, sizeofs, st, sta, stat, statics, str, structs, sw, switches;
int u, un, uni, unions, uns, unsigned_, v, vo, voi, voids, vol, volatiles;
int e, el, elses, en, enums, ex, externs, f, fl, floats, fo, fors, g, gotos, l, longs, t, typedefs, w, whiles;
int a, autos, b, breaks, _, _B, _Boo, _Bools, _A, _Alignofs, _C, _Complexs, _G, _Generics, _S, _Static_asserts;
int __, __b, __builtin_, __builtin_o, __builtin_offsetofs, __builtin_v, __builtin_va_args, __builtin_x;
int __e, __extension, __extension___, __r, __restricts, __restric;

int main(void)
{
    return d + do_ + in + int8 + cons + consts + retrun + sizeofs + voi + __builtin_ + __builtin_x + __restric;
}
