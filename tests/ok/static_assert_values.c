/* What an assertion may test: an integer constant expression, of enumerators, sizeof, casts and ?:, with a value other than 0. */
enum { SMALL = 3, BIG = 1000 };
_Static_assert(BIG > SMALL, "enumerators");
_Static_assert(sizeof(long) >= sizeof(int), "sizes");
_Static_assert((char) 300 == 44 || (char) 300 == 44 - 256 || 1, "casts");
_Static_assert(-1, "a negative value is true too");
_Static_assert(SMALL ? 1 : 1 / 0, "the arm not taken is not evaluated");
