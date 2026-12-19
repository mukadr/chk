/* expect: a bit-field's width, 9, is more than the 8 bits of 'unsigned char' */
struct S { unsigned char c : 9; };
