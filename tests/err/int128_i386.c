/* options: -std=gnu11 --target=i386-linux */
/* expect: '__int128' isn't on this target, whose long is 4 bytes */
/* GCC has no __int128 where long is 4 bytes. */
__int128 x;
