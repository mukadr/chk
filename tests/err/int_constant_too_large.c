/* expect: integer constant '18446744073709551616ull' is too large for any type */
unsigned long long x = 18446744073709551616ull;  /* 2^64: more bits than any type has */
