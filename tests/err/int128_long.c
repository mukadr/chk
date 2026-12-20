/* options: -std=gnu11 --target=x86_64-linux */
/* expect: invalid combination of type specifiers */
/* __int128 takes signed or unsigned, and nothing else. */
long __int128 x;
