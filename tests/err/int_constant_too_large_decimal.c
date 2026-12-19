/* expect: integer constant '9223372036854775808' is too large for any type it may have */
long long x = 9223372036854775808;  /* decimal, so signed: 2^63 is one too many for long long */
