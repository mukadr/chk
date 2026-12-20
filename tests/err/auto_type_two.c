/* options: -std=gnu11 */
/* expect: '__auto_type' declares one object, not several */
/* One declarator only, as GCC takes it. */
__auto_type a = 1, b = 2;
