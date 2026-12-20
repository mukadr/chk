/* options: -std=gnu11 --target=i386-linux */
/* expect: expected type, found '__int128_t' */
/* Not where the target has no __int128: there __int128_t is no type. */
__int128_t y;
