/* options: -std=gnu11 */
/* GNU C predeclares the typedef names __int128_t and __uint128_t where __int128 exists, as the kernel's u128 uses them. */
__uint128_t u = 0;
__int128_t i = -1;
_Static_assert(__builtin_types_compatible_p(__uint128_t, unsigned __int128), "the same type");
typedef __uint128_t u128;
u128 v = (u128) 1 << 100;
