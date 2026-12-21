/* options: -std=gnu11 */
/* A constant whose value chk doesn't know, as it reads no floating constant's, is still a constant: an enumerator after it isn't known either, until one is given; the enum's type takes it as not negative; and __builtin_choose_expr waits for it. The dump shows no value for each. */
enum G { G0 = (int) 4.0, G1, G2 = 3, G3 };
enum L { L0 = (int) 4.0, L1 } l;
enum { W = __builtin_choose_expr((int) 4.0 == 4, 1, 2) };
