/* A pp-number takes in more than a constant does (C99 6.4.8): each of these is one token, which -E prints as it is. */
#define ID(x) x
#define NAME(x) kmod_ ## x
9p 1.2.3 0x1e+1 1e+ 2.e-x ID(07z) NAME(9p)
