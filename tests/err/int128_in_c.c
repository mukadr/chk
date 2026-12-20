/* options: --target=x86_64-linux */
/* expect: expected type, found '__int128' */
/* In C, __int128 is a name, as chk takes GCC's keywords (see step 211), though GCC knows it in C too. */
__int128 x;
