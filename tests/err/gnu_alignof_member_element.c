/* options: -std=gnu11 */
/* expect: _Alignof can't be applied to an incomplete type */
/* Only a name or a member may have an incomplete type: an array of unknown size reached through a pointer may not. */
unsigned f(long (*p)[]) { return __alignof__(*p); }
