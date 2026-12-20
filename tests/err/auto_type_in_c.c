/* expect: expected type, found '__auto_type' */
/* C has no __auto_type: chk takes GCC's keywords for names there (see step 211), though GCC knows this one in every mode. */
__auto_type x = 1;
