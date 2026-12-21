/* expect: static assertion failed: "array" */
/* An array is aligned as its elements, so its alignment is known, and compared. */
_Static_assert(_Alignof(double [3]) == 1, "array");
